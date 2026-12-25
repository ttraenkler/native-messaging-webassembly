// Compiles a host with js2 for a WASI runtime. The workflow copies this into js2's scripts/ folder.
//   usage: tsx scripts/build_js2.mts <linear|wasi> <out.wasm> <host>
import { writeFileSync } from "node:fs";
import { compileProject } from "../src/index.js";

const [target, out, host] = process.argv.slice(2);
const options = { ir: true, target, environment: "wasi", emulateNode: true };
const { binary, errors } = await compileProject(host, options as Parameters<typeof compileProject>[1]);
if (!binary?.length) {
  for (const { severity, message } of errors) console.error(severity, message);
  process.exit(1);
}
writeFileSync(out, binary);
