"""Build a standalone host executable that runs embedded Aadi bytecode."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("source", type=Path)
parser.add_argument("-o", "--output", required=True, type=Path)
parser.add_argument("--compiler", default="aadi")
parser.add_argument("--cxx", default=os.environ.get("CXX", "c++"))
args = parser.parse_args()
root = Path(__file__).resolve().parents[1]
output = args.output.absolute()
if output.exists() or output.is_symlink():
    parser.error("output already exists")
with tempfile.TemporaryDirectory(dir=output.parent) as folder:
    tmp = Path(folder)
    bc = tmp/"main.aadiBC"
    subprocess.run([args.compiler, "compile", args.source, "-O2", "-o", bc],check=True)
    wrapper = tmp/"main.cpp"
    with wrapper.open("w") as stream:
        stream.write('#include "aadi/code.hpp"\nstatic const unsigned char image[]={\n')
        data = bc.read_bytes()
        for i in range(0,len(data),32):
            stream.write(",".join(map(str,data[i:i+32]))+",\n")
        stream.write(r"""
};
int main() {
  try {
    std::istringstream input(std::string(reinterpret_cast<const char*>(image), sizeof image));
    auto program = aadi::load(input);
    aadi::VM vm;
    vm.run(program);
    return 0;
  } catch (const aadi::Error &err) {
    std::cerr << "Aadi error: " << err.msg << "\n";
  } catch (const std::exception &err) {
    std::cerr << "Aadi error: " << err.what() << "\n";
  }
  return 1;
}
""")
    binary = tmp/("app.exe" if os.name=="nt" else "app")
    subprocess.run([args.cxx,"-std=c++20","-O2","-I",root/"include",wrapper,"-o",binary],check=True)
    os.link(binary,output)
