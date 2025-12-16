# NetlistHierarchy

`NetlistHierarchy` is a lightweight C++ command-line tool that parses Verilog netlists
and prints fully qualified hierarchical signal paths starting from a top module.

This tool focuses on **structure analysis**, not simulation.

---

## Features

- Removes line (`//`) and block (`/* ... */`) comments from Verilog
- Parses `module` definitions and instance declarations
- Builds a module–instance hierarchy
- Traverses the hierarchy from a specified top module
- Outputs hierarchical signal paths in dot notation

