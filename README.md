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

pseint-cli includes a built-in testing DSL for writing unit tests for your SubProceso functions. Test files use `PruebasDe`/`Probar`/`Verificar` blocks instead of a `Proceso` block.

### Syntax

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

### Keywords

| Keyword | Description |
|---|---|
| `PruebasDe` / `FinPruebasDe` | Defines a test suite with a name |
| `Probar` / `FinProbar` | Defines an individual test case with a description |
| `Verificar` | Asserts that an expression evaluates to the expected value |

### Example

```
SubProceso result <- Factorial(n)
    Definir result, i Como Entero
    result <- 1
    Para i <- 1 Hasta n Hacer
        result <- result * i
    FinPara
FinSubProceso

PruebasDe "Factorial"
    Probar "Factorial de 1 es 1"
        Verificar Factorial(1) = 1
    FinProbar
    Probar "Factorial de 5 es 120"
        Verificar Factorial(5) = 120
    FinProbar
FinPruebasDe
```

### Running tests

```bash
./pseint-cli examples/test_factorial.psc
```

Output:

```
=== Factorial ===
  ✓ Factorial de 1 es 1
  ✓ Factorial de 5 es 120
3 pasaron, 0 fallaron
```

The exit code is `0` if all tests pass, `1` if any test fails.

### Notes

- `PruebasDe` and `Proceso` are **mutually exclusive** — a file can contain one or the other, not both.
- You can define multiple `SubProceso` functions in the same file and test them all within a single `PruebasDe` block.
- Use `--color` for colored output.

## Integration Testing (Importar)

You can test `.psc` files that contain a `Proceso` by importing them from a separate test file. This lets you provide mock inputs and assert on the program's output.

### Syntax

```
Importar "file.psc" Como Alias

PruebasDe Alias
    Probar "test description"
        ConEntrada "input1", "input2", ...
        VerificarSalida Contiene "expected text"
    FinProbar
FinPruebasDe
```

### Keywords

| Keyword | Description |
|---|---|
| `Importar "file" Como Alias` | Imports a `.psc` file and assigns it an alias |
| `ConEntrada` / `Con Entrada` | Provides mock stdin values for the imported program |
| `VerificarSalida Contiene` / `Verificar Salida Contiene` | Asserts that the program's stdout contains the expected text |

### How it works

1. `Importar` loads and parses the target `.psc` file at parse time.
2. The `PruebasDe` block name must match the import alias.
3. Inside each `Probar`, `ConEntrada` queues inputs and `VerificarSalida` triggers execution of the imported program, capturing its stdout.
4. The imported program runs fresh for each `Probar` block (inputs and output reset between tests).
5. File paths are resolved relative to the test file's directory.

### Example

Given `sumar.psc`:

```
Proceso Sumar
    Definir a, b, resultado Como Entero;
    Escribir "Ingrese el primer numero:";
    Leer a;
    Escribir "Ingrese el segundo numero:";
    Leer b;
    resultado <- a + b;
    Escribir "La suma es: ", resultado;
FinProceso
```

Test file `test_sumar.psc`:

```
Importar "sumar.psc" Como Sumar

PruebasDe Sumar
    Probar "suma positivos"
        ConEntrada "3", "5"
        VerificarSalida Contiene "8"
    FinProbar
    Probar "suma con cero"
        ConEntrada "0", "7"
        VerificarSalida Contiene "7"
    FinProbar
    Probar "suma negativos"
        ConEntrada "-2", "-3"
        VerificarSalida Contiene "-5"
    FinProbar
FinPruebasDe
```

Running:

```bash
./pseint-cli test_sumar.psc
```

Output:

```
=== SUMAR ===
  ✓ suma positivos
  ✓ suma con cero
  ✓ suma negativos
3 pasaron, 0 fallaron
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
