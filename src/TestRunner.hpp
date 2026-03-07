#ifndef TESTRUNNER_HPP
#define TESTRUNNER_HPP
#include <string>
#include <vector>
#include <map>
#include <memory>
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

	void ResetTestCase() {
	}

	void Reset() {
		suites.clear(); current_suite=nullptr; total_passed=total_failed=0;
		imports.clear();
	}
};

extern TestRunnerState test_runner;
#endif
