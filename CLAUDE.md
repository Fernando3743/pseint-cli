# pseint-cli

A CLI interpreter for PSeInt pseudocode (Spanish-language educational pseudocode).

## Build

```bash
make clean && make
```

Compiler: `clang++` (or any C++17 compiler). Target: `./pseint-cli`.

## Run

```bash
./pseint-cli <file.psc> [options]
```

Options: `--norun`, `--nocheck`, `--color`, `--seed=N`, `--input=X`, `--noinput`, `--fortest`, `--rawerrors`, `--profile=FILE`.

## CRITICAL: File Encoding — ISO-8859-1 (Latin-1)

Most source files are **ISO-8859-1 encoded**, NOT UTF-8. They contain raw Latin-1 bytes for Spanish characters (ñ, á, é, í, ó, ú, etc.) in string literals and comments.

**The `Read` and `Edit` tools silently convert Latin-1 to UTF-8**, which corrupts character literals like `'ñ'` and breaks compilation with errors like:

```
error: character too large for enclosing character literal type
```

### Rules for editing ISO-8859-1 files

1. **NEVER use `Edit` or `Write` tools on ISO-8859-1 files.** These tools re-encode the file as UTF-8.
2. **Always use Python binary mode** to modify these files:
   ```python
   with open('src/FILE.cpp', 'rb') as f:
       content = f.read()
   content = content.replace(b'old', b'new')
   with open('src/FILE.cpp', 'wb') as f:
       f.write(content)
   ```
3. **Verify encoding is preserved** after edits: `file src/FILE.cpp` should show `ISO-8859 text`.
4. **If accidentally corrupted**, restore with `git checkout -- src/FILE.cpp` and reapply changes via Python.

### ISO-8859-1 files (DO NOT use Edit/Write)

All files under `src/` except newly created ones:
- `*.cpp`: Ejecutar, Evaluar, FuncsPredefs, Keywords, LangSettings, SynCheck, intercambio, strFuncs, utils
- `*.hpp`: FuncsManager, Instruccion, strFuncs
- `*.h`: DataValue, global, intercambio, new_memoria, utils

### Safe files (ASCII-only, Edit/Write OK)

- `src/main.cpp`, `src/ErrorHandler.cpp`, `src/case_map.cpp`, `src/ProgramaDump.cpp`
- `src/TestRunner.hpp`, `src/TestRunner.cpp` (new, created as UTF-8)
- `Makefile`, `src/*.hpp` headers that are ASCII-only
- `examples/*.psc`

When in doubt, run `file src/FILENAME` before editing.

## Architecture

### Key source files

| File | Purpose |
|------|---------|
| `src/main.cpp` | Entry point, CLI args, execution flow |
| `src/SynCheck.cpp` | Parser and syntax checker (most complex file) |
| `src/Ejecutar.cpp` | Execution engine (switch on InstructionType) |
| `src/Evaluar.cpp` | Expression evaluator |
| `src/Keywords.hpp/cpp` | Keyword enum and string registration |
| `src/Instruccion.hpp` | Instruction types, impl structs, variant |
| `src/new_memoria.h/cpp` | Variable memory management |
| `src/FuncsManager.hpp` | Function/SubProceso registry |
| `src/global.h/cpp` | Global flags (for_test, test_mode, etc.) |
| `src/TestRunner.hpp/cpp` | Test runner state for PruebasDe DSL |

### Parser flow (SynCheck.cpp)

1. `SynCheck()` is the entry point
2. Lines are normalized (uppercase, quote normalization `"` → `'`, bracket normalization `[]` → `()`)
3. Proceso/SubProceso headers are detected and registered
4. `Instrucciones()` does the main parse:
   - `BestMatch()` identifies the first keyword in each line
   - An `if/else if` chain sets `InstructionType` and pushes blocks to `bucles` stack
   - The `in_process` check (line ~778) rejects instructions outside Proceso/SubProceso blocks
   - Validation section verifies syntax for each instruction type
   - Block matching closes blocks (FinSi matches Si, FinPara matches Para, etc.)

### Adding new instructions

1. Add keyword enum to `Keywords.hpp` (before `KW_COUNT`)
2. Register keyword strings in `Keywords.cpp` (before the assertion loop)
3. Add instruction type to `InstructionType` enum in `Instruccion.hpp`
4. Add impl struct, extend `variant_t`, `setType` switch, and `InstImplHelper` in `Instruccion.hpp`
5. Add keyword recognition branch in `Instrucciones()` if/else chain in `SynCheck.cpp`
6. Add validation logic in the validation section of `SynCheck.cpp`
7. Add block matching if the instruction opens/closes a block
8. Add execution case in `Ejecutar.cpp` switch statement

### Important patterns

- `#define inst programa[prog_idx]` — used instead of reference because vector modifications invalidate references
- `bucles` — stack of block-opening instruction indices, used for matching open/close pairs
- `BestMatch()` — scans ALL keywords, returns the longest match at position 0 of the string
- After normalization, all text is uppercase, `"` becomes `'`, `[]` becomes `()`
- Error codes are sequential; update `// ULTIMO NRO DE ERROR UTILIZADO:` comment at top of SynCheck.cpp

### Testing DSL (PruebasDe)

The project has a testing DSL using `PruebasDe`/`Probar`/`Verificar` blocks. These are mutually exclusive with `Proceso` in the same file. The `test_mode` global flag controls execution flow in `main.cpp`.

## Conventions

- Indentation: tabs
- Language: Spanish for user-facing strings, mixed Spanish/English in code
- Error messages use `MkErrorMsg()` with `$` placeholders for keyword names
- The codebase uses `_expects()` macro for assertions (similar to assert)
