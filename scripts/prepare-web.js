const fs = require("node:fs");
const path = require("node:path");

const root = path.resolve(__dirname, "..");
const output = path.join(root, "dist");
const files = ["index.html", "app-shell.css", "javascript", "Content", "assets", "lib"];

fs.rmSync(output, { recursive: true, force: true });
fs.mkdirSync(output, { recursive: true });

for (const item of files) {
  const source = path.join(root, item);
  const destination = path.join(output, item);
  if (!fs.existsSync(source)) throw new Error("Required app asset is missing: " + item);
  fs.cpSync(source, destination, { recursive: true });
}

console.log("Prepared Our Sonic web assets in dist/");
