import { execFileSync } from "node:child_process";
import fs from "node:fs";
import path from "node:path";

function ensureWinLibsOnPath() {
  if (process.platform !== "win32") return;
  const localAppData = process.env.LOCALAPPDATA;
  if (!localAppData) return;

  const pkgRoot = path.join(localAppData, "Microsoft", "WinGet", "Packages");
  if (!fs.existsSync(pkgRoot)) return;

  for (const entry of fs.readdirSync(pkgRoot)) {
    if (entry.startsWith("BrechtSanders.WinLibs")) {
      const binDir = path.join(pkgRoot, entry, "mingw64", "bin");
      if (fs.existsSync(binDir) && !process.env.PATH?.includes(binDir)) {
        process.env.PATH = `${binDir};${process.env.PATH ?? ""}`;
      }
      break;
    }
  }
}

function run(cmd, args) {
  execFileSync(cmd, args, { stdio: "inherit" });
}

ensureWinLibsOnPath();

const [action, ...rest] = process.argv.slice(2);
const bin = process.platform === "win32" ? path.join("build", "ftxuicli.exe") : "./build/ftxuicli";

try {
  if (action === "build") {
    run("cmake", ["--preset", "default"]);
    run("cmake", ["--build", "--preset", "default"]);
  } else if (action === "dev") {
    if (!fs.existsSync(path.join("build", "CMakeCache.txt"))) {
      run("cmake", ["--preset", "default"]);
    }
    run("cmake", ["--build", "--preset", "default"]);
    run(bin, rest);
  } else if (action === "start") {
    run(bin, rest);
  } else if (action === "test") {
    run("ctest", ["--preset", "default", "--output-on-failure"]);
  } else {
    console.error(`Unknown action: ${action}`);
    process.exit(2);
  }
} catch (err) {
  process.exit(err.status ?? 1);
}
