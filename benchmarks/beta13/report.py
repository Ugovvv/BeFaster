"""Render the portable tables and paired bootstrap intervals from saved samples."""
import json
from pathlib import Path
import random
from statistics import median

root=Path(__file__).parent
data=json.loads((root/"results.json").read_text())
compile_data=json.loads((root/"compile.json").read_text())
rng=random.Random(1313)
def fmt(value, places=3):
    return f"{value:.{places}f}".replace(".",",")
def interval(reference, bf):
    # One index per randomized round, shared by both implementations.
    a,b=reference["raw_ms"],bf["raw_ms"]
    assert len(a)==len(b)
    rounds=range(len(a))
    ratios=[]
    for _ in range(5000):
        picks=rng.choices(rounds,k=len(a))
        ratios.append(median(a[i] for i in picks)/median(b[i] for i in picks))
    ratios.sort()
    return f"{fmt(reference['median_ms']/bf['median_ms'],2)}× [{fmt(ratios[125],2)}–{fmt(ratios[4874],2)}]"
def cell(v):
    return fmt(v["median_ms"])+" ± "+fmt(v["mad"])
rows=["# Resultados por implementação","","Tempos em ms, mediana ± desvio absoluto mediano (MAD). Fator = mediana da referência dividida pela de BeFaster. Acima de 1 favorece BeFaster. Entre colchetes, intervalo percentil exploratório de 95% com 5.000 reamostragens de pares por rodada. Não corrige comparações múltiplas, dependência temporal ou viés de escolha de algoritmo.","","## Produto matricial","","| Programa | 224 × 224 | Fator | 385 × 385 | Fator |","|---|---:|---:|---:|---:|"]
left,right=(v["results"] for v in data["sizes"].values())
def line(label,samples):
    cells=[label]
    for results in samples:
        v=results[label]
        cells.extend([cell(v),"—" if label=="BeFaster" else interval(v,results["BeFaster"])])
    return "| "+" | ".join(cells)+" |"
for label in sorted(left,key=lambda k:right[k]["median_ms"]):
    rows.append(line(label,[left,right]))
rows+=["","## Compilação incremental","","| Ferramenta | Sem alteração | Fator | Função sem uso | Fator | Edição ativa | Fator |","|---|---:|---:|---:|---:|---:|---:|"]
builds=compile_data["measurements"]
for label in builds["hit"]:
    rows.append(line(label,builds.values()))
(root/"TABLES.md").write_text("\n".join(rows)+"\n")
