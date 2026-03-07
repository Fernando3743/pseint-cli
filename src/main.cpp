#include <cstring>
#include <csignal>
#include <cstdlib>
#include "version.h"
#include "zcurlib.h"
#include "common.h"
#include "intercambio.h"
#include "new_memoria.h"
#include "global.h"
#include "utils.h"
#include "Evaluar.hpp"
#include "SynCheck.hpp"
#include "Ejecutar.hpp"
#include "FuncsManager.hpp"
#include "Programa.hpp"
#include "ErrorHandler.hpp"
#include "RunTime.hpp"
#include "Instruccion.hpp"
#include "TestRunner.hpp"
using namespace std;

LangSettings lang(LS_DO_NOT_INIT);

static int finish_process(int code) {
#if defined(__WIN32__) || defined(_WIN32)
	cout.flush();
	cerr.flush();
	std::_Exit(code);
#endif
	return code;
}

void on_signal(int s) {
	Inter.SetFinished(true);
	std::exit(finish_process(s));
}

void print_help() {
	cout << "pseint-cli - PSeInt pseudocode interpreter" << endl;
	cout << endl;
	cout << "Usage: pseint-cli <file.psc|file.test.psc> [options]" << endl;
	cout << endl;
	cout << "Options:" << endl;
	cout << "  --help, -h          Show this help message" << endl;
	cout << "  --version, -v       Show version information" << endl;
	cout << "  --color             Colorize terminal output" << endl;
	cout << "  --nocheck           Skip syntax checking" << endl;
	cout << "  --norun             Parse only, do not execute" << endl;
	cout << "  --seed=<num>        Set random seed for deterministic output" << endl;
	cout << "  --input=<str>       Predefined input value (can be repeated)" << endl;
	cout << "  --noinput           Read inputs from --input args only" << endl;
	cout << "  --profile=<file>    Load language profile configuration" << endl;
	cout << "  --fortest           Suppress interactive I/O for automated testing" << endl;
	cout << "  --rawerrors         Show errors without descriptions (for tooling)" << endl;
	cout << "  --<opt>=<0|1>       Override a language profile option" << endl;
}

int main(int argc, char* argv[]) {

	signal(SIGINT, on_signal);
	signal(SIGABRT, on_signal);
	signal(SIGTERM, on_signal);

	// Handle --version / --help early
	if (argc >= 2) {
		string arg(argv[1]);
		if (arg == "--version" || arg == "-v") {
			_print_version_info("pseint-cli");
			return finish_process(0);
		}
		if (arg == "--help" || arg == "-h") {
			print_help();
			return finish_process(0);
		}
	}

	lang.Reset();

	RunTime rt;

	bool
		check = true,
		run = true;
	int
		forced_seed = -1;

	char *filename = nullptr;
	for (int i = 1; i < argc; i++) {
		if (argv[i][0] == '-') {
			string str(argv[i]);
			if (str.substr(0, 7) == "--seed=")
				forced_seed = atoi(str.substr(7).c_str());
			else if (str.substr(0, 8) == "--input=")
				predef_input.push(str.substr(8));
			else if (str == "--rawerrors")
				raw_errors = true;
			else if (str == "--fortest")
				for_test = true;
			else if (str == "--norun")
				run = false;
			else if (str == "--color")
				colored_output = true;
			else if (str == "--nocheck")
				check = false;
			else if (str == "--noinput")
				noinput = true;
			else if (str.substr(0, 10) == "--profile=") {
				if (not lang.Load(str.substr(10))) {
					cerr << "Error: Could not load profile: " << str.substr(10) << endl;
					return finish_process(1);
				}
			} else if (str.substr(0, 2) == "--" && !lang.ProcessConfigLine(str.substr(2))) {
				cerr << "Error: Unknown option: " << str << endl;
				print_help();
				return finish_process(1);
			}
		} else {
			filename = argv[i];
		}
	}

	if (!filename) {
		cerr << "Error: No input file specified." << endl;
		cout << endl;
		print_help();
		return finish_process(1);
	}

	// Initialize
	rt.funcs.LoadPredefs();
	if (forced_seed == -1) srand(time(NULL)); else srand(forced_seed);

	Programa &programa = rt.prog;
	ErrorHandler &err_handler = rt.err;

	// Compute test file directory (for relative imports)
	{
		string filepath_str(filename);
		auto last_slash = filepath_str.find_last_of("/\\");
		test_file_dir = (last_slash != string::npos)
			? filepath_str.substr(0, last_slash + 1) : "./";
	}

	// Read file
	ifstream archivo(filename);
	if (!archivo.is_open()) {
		if (colored_output) setForeColor(COLOR_ERROR);
		cerr << "Error: Cannot open file \"" << filename << "\"" << endl;
		return finish_process(1);
	}
	for (string buffer; getline(archivo, buffer);)
		programa.PushBack(buffer);
	archivo.close();

	// Syntax check
	if (check) SynCheck(rt);
	if (check && err_handler.IsOk() && test_mode) {
		string filepath(filename);
		if (filepath.size() < 9 || filepath.substr(filepath.size() - 9) != ".test.psc") {
			Inter.SetLocation({1,1});
			err_handler.SyntaxError(358,"Los archivos de pruebas deben terminar en .test.psc.");
		}
	}

	// Execute
	if (err_handler.IsOk()) {
		if (run) {
			for (auto &pf : rt.funcs.GetAllSubs())
				pf.second->memoria->FakeReset();
			Inter.SetStarted();
			if (test_mode) {
				for (int i = 0; i < programa.GetInstCount(); ++i) {
					if (programa[i].type == IT_PRUEBASDE) {
						Memoria suite_memory(nullptr);
						memoria = &suite_memory;
						int fin = getImpl<IT_PRUEBASDE>(programa[i]).fin;
						Ejecutar(rt, i, fin);
						i = fin;
					}
				}
				Inter.SetFinished();
				if (test_runner.suites.size() > 1) {
					cout << endl << "=== Resumen ===" << endl;
					cout << test_runner.total_passed << " pasaron, " << test_runner.total_failed << " fallaron" << endl;
				}
				return finish_process(test_runner.total_failed > 0 ? 1 : 0);
			} else {
				const Funcion *main_func = rt.funcs.GetMainFunc();
				memoria = main_func->memoria.get();
				Inter.SetLocation(rt.prog[main_func->line_start].loc);
				Ejecutar(rt, main_func->line_start);
				Inter.SetFinished();
			}
		}
	} else {
		int errores = rt.err.GetErrorsCount();
		if (errores == 1) {
			show_user_info("*** Se encontr\xF3 1 error. ***");
		} else {
			show_user_info("*** Se encontraron ", errores, " errores. ***");
		}
		return finish_process(1);
	}

	return finish_process(0);
}
