#!/bin/bash

# Basic Test Suite for Philosophers Project

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Test counter
TESTS_RUN=0
TESTS_PASSED=0

# Test function
run_test() {
    local test_name="$1"
    local command="$2"
    local expected_result="$3"
    local timeout_duration="$4"
    
    echo -e "${BLUE}Running test: $test_name${NC}"
    TESTS_RUN=$((TESTS_RUN + 1))
    
    if [ "$timeout_duration" != "" ]; then
        timeout $timeout_duration $command > /dev/null 2>&1
        result=$?
    else
        $command > /dev/null 2>&1
        result=$?
    fi
    
    if [ $result -eq $expected_result ]; then
        echo -e "${GREEN}✓ PASS${NC}"
        TESTS_PASSED=$((TESTS_PASSED + 1))
    else
        echo -e "${RED}✗ FAIL (expected $expected_result, got $result)${NC}"
    fi
    echo
}

# Compile check
echo -e "${YELLOW}=== COMPILATION TEST ===${NC}"
make fclean > /dev/null 2>&1
run_test "Compilation" "make" 0

if [ ! -f "./philo" ]; then
    echo -e "${RED}ERROR: philo executable not found. Compilation failed.${NC}"
    exit 1
fi

# Argument validation tests
echo -e "${YELLOW}=== ARGUMENT VALIDATION TESTS ===${NC}"
run_test "No arguments" "./philo" 1
run_test "Too few arguments" "./philo 5 800 200" 1
run_test "Too many arguments" "./philo 5 800 200 200 7 extra" 1
run_test "Invalid number of philosophers" "./philo 0 800 200 200" 1
run_test "Invalid time to die" "./philo 5 0 200 200" 1
run_test "Non-numeric argument" "./philo five 800 200 200" 1
run_test "Negative argument" "./philo 5 -800 200 200" 1

# Basic functionality tests
echo -e "${YELLOW}=== BASIC FUNCTIONALITY TESTS ===${NC}"
run_test "Single philosopher (should die)" "./philo 1 800 200 200" 0 "2s"
run_test "Two philosophers" "./philo 2 800 200 200 1" 0 "3s"
run_test "Five philosophers" "./philo 5 800 200 200 2" 0 "5s"
run_test "Valid arguments with meals" "./philo 4 800 200 200 5" 0 "5s"

# Edge case tests
echo -e "${YELLOW}=== EDGE CASE TESTS ===${NC}"
run_test "Minimum timing" "./philo 4 200 100 100" 0 "2s"
run_test "Large number of philosophers" "./philo 50 800 200 200 3" 0 "10s"
run_test "Single meal requirement" "./philo 5 800 200 200 1" 0 "3s"

# Death timing tests
echo -e "${YELLOW}=== DEATH TIMING TESTS ===${NC}"
run_test "Should die quickly (tight timing)" "./philo 4 310 200 100" 0 "3s"
run_test "Should survive (loose timing)" "./philo 4 800 200 200 2" 0 "5s"

# Norminette test (if available)
echo -e "${YELLOW}=== CODE STYLE TEST ===${NC}"
if command -v norminette &> /dev/null; then
    run_test "Norminette check" "norminette src includes" 0
else
    echo -e "${YELLOW}Norminette not found, skipping style check${NC}"
fi

# Memory leak test (if valgrind available)
echo -e "${YELLOW}=== MEMORY TEST ===${NC}"
if command -v valgrind &> /dev/null; then
    echo -e "${BLUE}Running Valgrind test (this may take a while)...${NC}"
    timeout 10s valgrind --leak-check=full --error-exitcode=1 ./philo 4 800 200 200 3 > /dev/null 2>&1
    if [ $? -eq 0 ]; then
        echo -e "${GREEN}✓ No memory leaks detected${NC}"
        TESTS_PASSED=$((TESTS_PASSED + 1))
    else
        echo -e "${RED}✗ Memory leaks detected or program crashed${NC}"
    fi
    TESTS_RUN=$((TESTS_RUN + 1))
else
    echo -e "${YELLOW}Valgrind not found, skipping memory test${NC}"
fi

# Results summary
echo -e "${YELLOW}=== TEST RESULTS SUMMARY ===${NC}"
echo -e "Tests run: $TESTS_RUN"
echo -e "Tests passed: $TESTS_PASSED"
echo -e "Tests failed: $((TESTS_RUN - TESTS_PASSED))"

if [ $TESTS_PASSED -eq $TESTS_RUN ]; then
    echo -e "${GREEN}🎉 ALL TESTS PASSED!${NC}"
    exit 0
else
    echo -e "${RED}❌ SOME TESTS FAILED${NC}"
    exit 1
fi