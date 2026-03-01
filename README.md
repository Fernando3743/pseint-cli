# pseint-cli

A command-line interpreter for [PSeInt](http://pseint.sourceforge.net) pseudocode (`.psc` files), designed for batch execution and automated testing of pseudocode scripts.

## Motivation

[PSeInt](http://pseint.sourceforge.net) is an excellent educational tool for learning programming through pseudocode in Spanish, but its GUI-based workflow makes it difficult to run and evaluate large amounts of scripts quickly. **pseint-cli** strips out the graphical interface and provides a pure command-line interpreter, making it easy to:

- Run `.psc` scripts directly from the terminal
- Provide predefined inputs for non-interactive execution
- Integrate pseudocode testing into automated workflows
- Evaluate large batches of student scripts efficiently

## Building

Requires a C++17 compiler (clang++ or g++).

```bash
make
```

## Usage

```bash
./pseint-cli <file.psc> [options]
```

### Options

| Option | Description |
|---|---|
| `--help`, `-h` | Show help message |
| `--version`, `-v` | Show version information |
| `--color` | Colorize terminal output |
| `--nocheck` | Skip syntax checking |
| `--norun` | Parse only, do not execute |
| `--seed=<num>` | Set random seed for deterministic output |
| `--input=<str>` | Predefined input value (can be repeated) |
| `--noinput` | Read inputs from `--input` args only |
| `--profile=<file>` | Load language profile configuration |
| `--fortest` | Suppress interactive I/O for automated testing |
| `--rawerrors` | Show errors without descriptions (for tooling) |

### Examples

Run a simple script:

```bash
./pseint-cli examples/hola_mundo.psc
```

Run with predefined inputs (no interactive prompts):

```bash
./pseint-cli script.psc --input="42" --input="hello" --noinput
```

Syntax check only (no execution):

```bash
./pseint-cli script.psc --norun
```

Deterministic output for testing:

```bash
./pseint-cli script.psc --seed=123 --fortest --noinput
```

## Attribution

This project is a simplified, CLI-only version of **PSeInt** (PSeudo Intérprete), originally created by **Pablo Novara** (zaskar_84@yahoo.com.ar).

- **Original project:** [http://pseint.sourceforge.net](http://pseint.sourceforge.net)
- **Original author:** Pablo Novara
- **Original license:** GNU General Public License v2.0 (GPLv2)

The original PSeInt is a full-featured pseudocode IDE with a graphical interface, flow diagram editor, and more. This project extracts and adapts the core interpreter for command-line use.

## License

This project is licensed under the **GNU General Public License v2.0**, the same license as the original PSeInt project. See [LICENSE](LICENSE) for the full text.

Copyright (C) Pablo Novara — Original PSeInt project
Copyright (C) Luis Fernando — CLI adaptation and modifications
