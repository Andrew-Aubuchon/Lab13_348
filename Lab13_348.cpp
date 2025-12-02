#include <iostream>
#include <vector>
#include <string>

/*
 * EECS 348 - Lab 13: Debugging and Testing
 * Name: Andrew Aubuchon
 * KUID: xxxxxxxx
 *
 * Description:
 * In this lab we’re looking at faults, error state, and failure.
 * 
 * Q1. Is there a fault in the program? If so, where and why?
 *
 * There is a faultb in the for-loop header of the original function:
 *
 *     for (int i = 1; i < attendance_records.size(); ++i)
 *
 * The loop starts at index 1 instead of index 0, so the first lecture
 * (attendance_records[0]) is never checked. The purpose of the function is to
 * count how many lectures the student misses out of all of them, so skipping
 * the first one is incorrect.
 *
 * Q2. Give a test case that does NOT execute the fault, or explain why
 *     that’s impossible. Include expected vs actual output.
 *
 * In this function, the incorrect code is the loop header itself. That line
 * always runs every time the function is called, no matter what the input
 * vector looks like. There’s no alternate path that skips it.
 *
 * So there is no test case where the function runs but the fault is not
 * executed. Therefore, it’s impossible to have an input that doesn’t
 * execute the faulty line. What we can have are test cases where the
 * fault doesn’t actually change the final result.
 *
 * ------------------------------------------------------------
 * Q3. Test case that executes the fault but does NOT result in
 *     an error state.
 *
 * The bug only matters if the first lecture (index 0) is an absence (0).
 * If the first lecture is present (1), then skipping it doesn’t change
 * the number of absences at all.
 *
 *
 * Correct behavior (spec / fixed function):
 *   Total absences = 0  ? student should NOT fail
 *   Expected output = false
 *
 * Original (buggy) function:
 *   It starts the loop at i = 1, but all entries are still 1, so the
 *   absence count is also 0. It returns false as well.
 *
 * Expected output = false
 * Actual output   = false
 *
 * The fault definitely executes here, but the internal state (the absence
 * count) is still correct. So there is no error state and no failure.
 *
 * ------------------------------------------------------------
 * Q4. Test case that creates an error state but does NOT cause
 *     a failure.
 *
 * Now we want the fault to actually mess up the internal value (absent
 * count), but we still want the final true/false answer to come out the
 * same as the correct function.
 *
 * That can happen if lecture 0 is absent, but even if we counted it,
 * the total absences would still be less than 3.
 *
 * Example test case:
 *   attendance = [0,0,1,1,1,1,1,1,1,1]
 *
 * Correct behavior:
 *   Real absences = 2 (lectures 0 and 1)
 *   2 < 3 ? student should NOT fail
 *   Expected output = false
 *
 * Buggy function:
 *   Starts at i = 1, so it only sees the absence at index 1.
 *   Buggy absences = 1 (this is wrong; it should be 2).
 *   1 < 3 ? returns false.
 *
 * Expected output = false
 * Actual output   = false
 *
 * Here the internal state (absence count) is wrong, so that’s an
 * error state. However, both 1 and 2 are still under the cutoff of 3,
 * so the final output doesn’t change. That means there is no failure.
 *
 * ------------------------------------------------------------
 * Q5. Test case that results in a failure.
 *
 * For a failure, the wrong internal value has to actually change the
 * final answer. A simple way to do that is to make the *real* number
 * of absences exactly 3, and have one of those absences at index 0 so
 * the bug hides it.
 *
 * Example test case:
 *   attendance = [0,0,0,1,1,1,1,1,1,1]
 *
 * Correct behavior:
 *   Real absences = 3 (lectures 0, 1, and 2)
 *   3 >= 3 ? student SHOULD fail
 *   Expected output = true
 *
 * Buggy function:
 *   Starts at i = 1, so it only counts indices 1 and 2 as absences.
 *   Buggy absences = 2
 *   2 >= 3 ? ? false
 *   So the buggy function says the student does NOT fail.
 *
 * Expected output = true
 * Actual output   = false
 *
 * In this case, the internal error changes the return value, so this
 * test actually shows a failure.
 */

 // ------------------------------------------------------------------
 // Original erroneous function (matches the lab, just formatted nicely)
 // ------------------------------------------------------------------
bool fail_lecture_original(const std::vector<int>& attendance_records) {
    int absentcount = 0;
    // BUG: starts counting at index 1, so lecture 0 never gets checked
    for (int i = 1; i < static_cast<int>(attendance_records.size()); ++i) {
        absentcount += (attendance_records[i] == 0);
    }
    return absentcount >= 3;
}

// ------------------------------------------------------------------
// Correct version that follows the intended behavior.
// ------------------------------------------------------------------
bool fail_lecture_correct(const std::vector<int>& attendance_records) {
    int absentcount = 0;
    for (int i = 0; i < static_cast<int>(attendance_records.size()); ++i) {
        absentcount += (attendance_records[i] == 0);
    }
    return absentcount >= 3;
}

// Helper function to print a single test case and both results
void print_test(const std::string& name, const std::vector<int>& rec) {
    bool expected = fail_lecture_correct(rec);
    bool actual = fail_lecture_original(rec);

    std::cout << name << ":\n  attendance = [";
    for (size_t i = 0; i < rec.size(); ++i) {
        std::cout << rec[i];
        if (i + 1 < rec.size()) std::cout << ", ";
    }
    std::cout << "]\n";

    std::cout << "  expected (correct spec, fail?) = "
        << (expected ? "true" : "false") << "\n";
    std::cout << "  actual   (original buggy func) = "
        << (actual ? "true" : "false") << "\n\n";
}

int main() {
    std::cout << "Lab 13: Debugging and Testing – Attendance examples\n\n";

    // Q3: fault executed, but no error state
    std::vector<int> q3 = { 1,1,1,1,1,1,1,1,1,1 };

    // Q4: error state, but no failure
    std::vector<int> q4 = { 0,0,1,1,1,1,1,1,1,1 };

    // Q5: actual failure
    std::vector<int> q5 = { 0,0,0,1,1,1,1,1,1,1 };

    print_test("Q3 test (fault executed, no error state)", q3);
    print_test("Q4 test (error state, no failure)", q4);
    print_test("Q5 test (failure)", q5);

    // Q2 is purely explained in the comments since there is no way to
    // run the function without executing the faulty loop header.

    return 0;
}
