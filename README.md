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

## Testing Framework

pseint-cli includes a built-in testing DSL for writing both unit tests for `SubProceso` functions and integration tests for imported `.psc` programs.

Test files must end in `.test.psc`. A file that contains `PruebasDe` but does not use the `.test.psc` suffix is rejected.

### Unit tests for local `SubProceso`

```
SubProceso result <- MyFunction(args)
    // ... implementation ...
FinSubProceso

PruebasDe "Test suite name"
    Probar "Test case description"
        Verificar MyFunction(args) = expected_value
    FinProbar
FinPruebasDe
```

### Integration tests for imported `.psc` programs

```
Importar "sumar.psc" Como Sumar
Importar "restar.psc" Como Restar

PruebasDe "Aritmetica"
    Probar "suma positivos"
        VerificarSalida Sumar(3, 5) Contiene "8"
    FinProbar
    Probar "resta positivos"
        VerificarSalida Restar(9, 4) Contiene "5"
    FinProbar
FinPruebasDe
```

### Keywords

| Keyword | Description |
|---|---|
| `PruebasDe` / `FinPruebasDe` | Defines a named test suite |
| `Probar` / `FinProbar` | Defines an individual test case |
| `Verificar` | Asserts that a local expression evaluates to true |
| `Importar "file" Como Alias` | Imports a `.psc` file and assigns it an alias |
| `VerificarSalida Alias(args) Contiene "texto"` | Runs an imported program with evaluated arguments as stdin and asserts its stdout contains the expected text |

### How imported tests work

1. `Importar` loads and parses the target `.psc` file at syntax-check time.
2. Each `VerificarSalida Alias(...) Contiene ...` line executes the imported program from a clean state.
3. Every argument in `Alias(...)` is evaluated as a normal expression in the current test case, then converted to the same user-visible text used by the interpreter for I/O.
4. The imported program receives those values through stdin in order.
5. `Contiene` performs a case-insensitive check against captured stdout.
6. Import paths are resolved relative to the `.test.psc` file's directory.

### Running tests

```bash
./pseint-cli examples/test_factorial.test.psc
./pseint-cli examples/test_importar.test.psc
./pseint-cli examples/test_multi_imports.test.psc
```

Output:

```
=== Factorial ===
  ✓ Factorial de 1 es 1
  ✓ Factorial de 5 es 120
  ✓ Factorial de 10 es 3628800
3 pasaron, 0 fallaron
```

The exit code is `0` if all tests pass, `1` if any test fails.

### Notes

- `PruebasDe` and `Proceso` are **mutually exclusive** in the same source file.
- A `.test.psc` file can import multiple `.psc` programs and exercise them from the same suite.
- Imported aliases must be unique inside the test file.
- The old `ConEntrada` syntax is no longer supported.
- Use `--color` for colored output.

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
