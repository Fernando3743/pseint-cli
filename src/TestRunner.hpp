#ifndef TESTRUNNER_HPP
#define TESTRUNNER_HPP
#include <string>
#include <vector>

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
	void Reset() { suites.clear(); current_suite=nullptr; total_passed=total_failed=0; }
};

extern TestRunnerState test_runner;
#endif
