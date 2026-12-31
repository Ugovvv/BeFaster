const vscode = require('vscode');
const assert = require('node:assert/strict');
const path = require('node:path');
const fs = require('node:fs/promises');
const { execFileSync } = require('node:child_process');
const wait = ms => new Promise(resolve => setTimeout(resolve, ms));

exports.run = async () => {
    const cwd = vscode.workspace.workspaceFolders[0].uri.fsPath;
    const doc = await vscode.workspace.openTextDocument(path.join(cwd, 'src/main.bfster'));
    const editor = await vscode.window.showTextDocument(doc);
    assert.equal(doc.languageId, 'befaster');
    await vscode.extensions.getExtension('befaster-local.befaster').activate();
    const replace = async text => assert(await editor.edit(edit =>
        edit.replace(new vscode.Range(doc.positionAt(0), doc.positionAt(doc.getText().length)), text)));
    const errors = () => vscode.languages.getDiagnostics(doc.uri).filter(d => d.source === 'bfster');
    await replace('fn main():\n    val x: bool = 1\n    @::out(x)\n');
    for (let i=0; i<100 && !errors().length; i++) await wait(100);
    assert.match(errors()[0]?.message || '', /esperava bool/);
    await replace('fn main():\n    val x: i32 = 42\n    @::out(x)\n');
    for (let i=0; i<100 && errors().length; i++) await wait(100);
    assert.equal(errors().length, 0);
    const run = vscode.commands.executeCommand;
    const completions = await run('vscode.executeCompletionItemProvider', doc.uri, new vscode.Position(1, 4));
    for (const label of ['Gc', 'Vec', '@::adopt', '@::parallel_count']) {
        assert.ok(completions.items.some(item => item.label === label), label);
    }
    const pos = new vscode.Position(2, 11);
    const defs = await run('vscode.executeDefinitionProvider', doc.uri, pos);
    assert.equal(defs[0].range.start.line, 1);
    const hovers = await run('vscode.executeHoverProvider', doc.uri, pos);
    assert.match(hovers[0].contents[0].value, /i32/);
    const rename = await run('vscode.executeDocumentRenameProvider', doc.uri, pos, 'answer');
    assert.equal(rename.get(doc.uri).length, 2);
    for (const action of ['check', 'build', 'run', 'test', 'mir', 'bench', 'stats', 'expand']) {
        assert.equal(await run('befaster.' + action), 0);
    }
    assert.equal(execFileSync(path.join(cwd, '.bfster/debug/main'), {encoding:'utf8'}), '42\n');
    // The importer remains open and unchanged throughout both disk edits.
    const leaf = path.join(cwd, 'src/leaf.bfster');
    await fs.writeFile(leaf, 'fn n():i32{ret 1}');
    await fs.writeFile(path.join(cwd, 'src/middle.bfster'),
        'use local::leaf\nfn get():i32{ret leaf::n()}');
    await replace('use local::middle\nfn main(){@::out(middle::get())}');
    const definition = await run('vscode.executeDefinitionProvider', doc.uri, new vscode.Position(1, 26));
    assert.equal(path.basename(definition[0].uri.fsPath), 'middle.bfster');
    await fs.writeFile(leaf, 'fn n():i64{ret 1}');
    for (let i=0; i<100 && !errors().length; i++) await wait(100);
    assert.match(errors()[0]?.message || '', /i32/);
    await fs.writeFile(leaf, 'fn n():i32{ret 2}');
    for (let i=0; i<100 && errors().length; i++) await wait(100);
    assert.equal(errors().length, 0);
    console.log('BeFaster VS Code OK');
};
