#ifndef TESTRUNNER_HPP
#define TESTRUNNER_HPP
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <queue>
#include "RunTime.hpp"

struct ImportedProgram {
	std::string alias;
	std::string filepath;
	std::unique_ptr<RunTime> rt;
};

struct TestResult {
	std::string descripcion;
	bool passed;
	std::string mensaje_fallo;
};

struct TestSuiteResult {
	std::string nombre;
	std::vector<TestResult> resultados;
};

struct TestRunnerState {
	std::vector<TestSuiteResult> suites;
	TestSuiteResult *current_suite = nullptr;
	bool current_test_failed = false;
	std::string current_test_fail_msg;
	int total_passed = 0;
	int total_failed = 0;

	// Import registry
	std::map<std::string, std::unique_ptr<ImportedProgram>> imports;

	// Per-test-case integration test state
	std::queue<std::string> pending_inputs;
	bool has_run_imported = false;
	std::string captured_output;
	std::string current_suite_alias;  // empty if not an import-bound suite

	void ResetTestCase() {
		while (!pending_inputs.empty()) pending_inputs.pop();
		has_run_imported = false;
		captured_output.clear();
	}

	void Reset() {
		suites.clear(); current_suite=nullptr; total_passed=total_failed=0;
		imports.clear();
		ResetTestCase();
		current_suite_alias.clear();
	}
};

extern TestRunnerState test_runner;
#endif
