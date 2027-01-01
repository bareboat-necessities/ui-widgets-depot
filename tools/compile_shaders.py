#!/usr/bin/env python3
# Copyright (c) 2026 Mikhail Grushinskiy

"""Compiles shaders/ to src/vulkan/shaders.inc, which is committed so that builds need no shader compiler.

Needs glslangValidator and, for smaller code, spirv-opt.
"""
import pathlib
import shutil
import struct
import subprocess
import tempfile

root = pathlib.Path(__file__).resolve().parent.parent
output = ["// Copyright (c) 2026 Mikhail Grushinskiy\n\n// Generated from shaders/ by tools/compile_shaders.py. Do not edit.\n"]
with tempfile.TemporaryDirectory() as directory:
    for name in ("widget.vert", "widget.frag"):
        binary = pathlib.Path(directory, name + ".spv")
        subprocess.run(["glslangValidator", "-V", "--quiet", "--target-env", "vulkan1.0", root / "shaders" / name,
                        "-o", binary], check=True)
        if shutil.which("spirv-opt"):
            subprocess.run(["spirv-opt", "-O", "--strip-debug", binary, "-o", binary], check=True)
        data = binary.read_bytes()
        words = [f"0x{word:08x}" for (word,) in struct.iter_unpack("<I", data)]
        output.append(f"constexpr std::uint32_t {name.replace('.', '_')}[]{{")
        output += ["  " + ", ".join(words[i:i + 10]) + "," for i in range(0, len(words), 10)]
        output.append("};\n")
(root / "src" / "vulkan" / "shaders.inc").write_text("\n".join(output), encoding="utf-8", newline="\n")
