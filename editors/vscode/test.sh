#!/usr/bin/env bash
set -eu
unset ELECTRON_RUN_AS_NODE VSCODE_IPC_HOOK_CLI
root=$(cd ../.. && pwd)
export PATH="$root/target/release:$PATH"
temp=$(mktemp -d)
trap 'if [ "$?" != 0 ]; then tail -30 "$temp"/data/logs/*/window*/exthost/exthost.log || true; fi; rm -rf "$temp"' EXIT
bfster new "$temp/sample"
timeout 100s "${VSCODE_BIN:-/usr/share/code/code}" --user-data-dir="$temp/data" --extensions-dir="$temp/extensions" --disable-extensions \
  --disable-workspace-trust --skip-welcome --skip-release-notes --disable-gpu \
  --extensionDevelopmentPath="$PWD" --extensionTestsPath="$PWD/test.js" "$temp/sample"
test -x "$temp/sample/.bfster/debug/main"
