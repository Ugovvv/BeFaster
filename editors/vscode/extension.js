const vscode = require('vscode');
const { LanguageClient } = require('vscode-languageclient/node');
const { spawn } = require('node:child_process');
const path = require('node:path');
let client;

async function activate(ctx) {
    const compiler = vscode.workspace.getConfiguration('befaster').get('compilerPath');
    const output = vscode.window.createOutputChannel('BeFaster');
    const modules = vscode.workspace.createFileSystemWatcher('**/{*.bfster,bfster.lock}');
    ctx.subscriptions.push(output, modules);
    client = new LanguageClient('befaster', 'BeFaster', {
        command: compiler, args: ['lsp']
    }, {
        synchronize: { fileEvents: modules },
        documentSelector: [{ scheme: 'file', language: 'befaster' }]
    });
    for (const action of ['check', 'build', 'run', 'test', 'mir', 'bench', 'stats', 'expand']) {
        ctx.subscriptions.push(vscode.commands.registerCommand('befaster.' + action, async () => {
            const doc = vscode.window.activeTextEditor?.document;
            if (!doc || doc.languageId !== 'befaster' || doc.uri.scheme !== 'file') {
                vscode.window.showErrorMessage('Abra um arquivo .bfster local.');
                return;
            }
            if (doc.isDirty && !(await doc.save())) return;
            const cwd = vscode.workspace.getWorkspaceFolder(doc.uri)?.uri.fsPath || path.dirname(doc.fileName);
            const args = action === 'stats' ? ['run', doc.fileName, '--release', '--stats'] : action === 'test' ? ['test'] : [action, doc.fileName];
            output.show(true);
            output.appendLine('> bfster ' + args.join(' '));
            return new Promise(resolve => {
                const proc = spawn(compiler, args, { cwd, stdio: ['ignore', 'pipe', 'pipe'] });
                for (const stream of [proc.stdout, proc.stderr]) {
                    stream.setEncoding('utf8');
                    stream.on('data', data => output.append(data));
                }
                proc.on('error', err => output.appendLine(err.message));
                proc.on('close', code => {
                    output.appendLine('Saída ' + code);
                    resolve(code);
                });
            });
        }));
    }
    await client.start();
}

async function deactivate() {
    await client?.stop();
}
module.exports = { activate, deactivate };
