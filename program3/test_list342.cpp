#include <iostream>
#include <cassert>
#include <sstream>
#include <fstream>
#include "list342.h"
#include "child.h"

using namespace std;

// test counters
int tests_passed = 0;
int tests_failed = 0;

// helper function to report test results
void assert_test(bool condition, const string& test_name) {
    if (condition) {
        cout << "[PASS] " << test_name << endl;
        tests_passed++;
    } else {
        cout << "[FAIL] " << test_name << endl;
        tests_failed++;
    }
}

// ============================================================================
// CONSTRUCTOR TESTS
// ============================================================================

void test_default_constructor() {
    cout << "\n=== Testing Default Constructor ===" << endl;

    List342<int> list;
    assert_test(list.Size() == 0, "Empty list has size 0");

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "", "Empty list outputs nothing");
}

void test_copy_constructor() {
    cout << "\n=== Testing Copy Constructor ===" << endl;

    List342<int> list1;
    int a = 1, b = 2, c = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list1.Insert(&c);

    List342<int> list2(list1);
    assert_test(list2.Size() == 3, "Copied list has correct size");
    assert_test(list1 == list2, "Copied list equals original");

    // verify deep copy by modifying original
    int d = 4;
    list1.Insert(&d);
    assert_test(list1.Size() == 4, "Original list size is 4");
    assert_test(list2.Size() == 3, "Copied list size unchanged at 3");
    assert_test(list1 != list2, "Lists are independent after copy");
}

void test_copy_constructor_empty() {
    cout << "\n=== Testing Copy Constructor with Empty List ===" << endl;

    List342<int> list1;
    List342<int> list2(list1);
    assert_test(list2.Size() == 0, "Copied empty list has size 0");
}

// ============================================================================
// INSERT TESTS
// ============================================================================

void test_insert_into_empty() {
    cout << "\n=== Testing Insert into Empty List ===" << endl;

    List342<int> list;
    int val = 5;
    assert_test(list.Insert(&val), "Insert into empty list succeeds");
    assert_test(list.Size() == 1, "Size is 1 after insert");
}

void test_insert_at_beginning() {
    cout << "\n=== Testing Insert at Beginning ===" << endl;

    List342<int> list;
    int a = 5, b = 3, c = 1;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "135", "Elements inserted in sorted order");
}

void test_insert_at_end() {
    cout << "\n=== Testing Insert at End ===" << endl;

    List342<int> list;
    int a = 1, b = 3, c = 5;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "135", "Elements inserted at end correctly");
}

void test_insert_in_middle() {
    cout << "\n=== Testing Insert in Middle ===" << endl;

    List342<int> list;
    int a = 1, b = 5, c = 3;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "135", "Elements inserted in middle correctly");
}

void test_insert_duplicates() {
    cout << "\n=== Testing Insert Duplicates ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 2, d = 3;
    assert_test(list.Insert(&a), "First insert of 1 succeeds");
    assert_test(list.Insert(&b), "First insert of 2 succeeds");
    assert_test(!list.Insert(&c), "Duplicate insert of 2 fails");
    assert_test(list.Insert(&d), "Insert of 3 succeeds");
    assert_test(list.Size() == 3, "Size is 3 (duplicate not counted)");
}

void test_insert_nullptr() {
    cout << "\n=== Testing Insert nullptr ===" << endl;

    List342<int> list;
    assert_test(!list.Insert(nullptr), "Insert nullptr fails");
    assert_test(list.Size() == 0, "Size remains 0 after nullptr insert");
}

void test_insert_many_elements() {
    cout << "\n=== Testing Insert Many Elements ===" << endl;

    List342<int> list;
    int values[100];
    for (int i = 0; i < 100; i++) {
        values[i] = 99 - i;  // insert in reverse order
        list.Insert(&values[i]);
    }
    assert_test(list.Size() == 100, "100 elements inserted");

    // verify sorted order
    ostringstream oss;
    oss << list;
    ostringstream expected;
    for (int i = 0; i < 100; i++) {
        expected << i;
    }
    assert_test(oss.str() == expected.str(), "Large list maintains sorted order");
}

void test_insert_negative_numbers() {
    cout << "\n=== Testing Insert Negative Numbers ===" << endl;

    List342<int> list;
    int a = -5, b = -1, c = -10, d = 0, e = 5;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);
    list.Insert(&d);
    list.Insert(&e);

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "-10-5-105", "Negative numbers sorted correctly");
}

// ============================================================================
// REMOVE TESTS
// ============================================================================

void test_remove_from_empty() {
    cout << "\n=== Testing Remove from Empty List ===" << endl;

    List342<int> list;
    int result;
    assert_test(!list.Remove(5, result), "Remove from empty list fails");
}

void test_remove_from_head() {
    cout << "\n=== Testing Remove from Head ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(list.Remove(1, result), "Remove from head succeeds");
    assert_test(result == 1, "Correct value returned");
    assert_test(list.Size() == 2, "Size is 2 after remove");
}

void test_remove_from_tail() {
    cout << "\n=== Testing Remove from Tail ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(list.Remove(3, result), "Remove from tail succeeds");
    assert_test(result == 3, "Correct value returned");
    assert_test(list.Size() == 2, "Size is 2 after remove");
}

void test_remove_from_middle() {
    cout << "\n=== Testing Remove from Middle ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(list.Remove(2, result), "Remove from middle succeeds");
    assert_test(result == 2, "Correct value returned");
    assert_test(list.Size() == 2, "Size is 2 after remove");
}

void test_remove_non_existent() {
    cout << "\n=== Testing Remove Non-existent Element ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(!list.Remove(99, result), "Remove non-existent element fails");
    assert_test(list.Size() == 3, "Size unchanged after failed remove");
}

void test_remove_last_element() {
    cout << "\n=== Testing Remove Last Element ===" << endl;

    List342<int> list;
    int a = 5, result;
    list.Insert(&a);

    assert_test(list.Remove(5, result), "Remove last element succeeds");
    assert_test(result == 5, "Correct value returned");
    assert_test(list.Size() == 0, "List is empty after removing last element");
}

void test_remove_all_elements() {
    cout << "\n=== Testing Remove All Elements ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    list.Remove(1, result);
    list.Remove(2, result);
    list.Remove(3, result);

    assert_test(list.Size() == 0, "All elements removed, size is 0");
    assert_test(!list.Remove(1, result), "Cannot remove from empty list");
}

// ============================================================================
// PEEK TESTS
// ============================================================================

void test_peek_empty_list() {
    cout << "\n=== Testing Peek on Empty List ===" << endl;

    List342<int> list;
    int result;
    assert_test(!list.Peek(5, result), "Peek on empty list fails");
}

void test_peek_at_head() {
    cout << "\n=== Testing Peek at Head ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(list.Peek(1, result), "Peek at head succeeds");
    assert_test(result == 1, "Correct value returned");
    assert_test(list.Size() == 3, "Size unchanged after peek");
}

void test_peek_at_tail() {
    cout << "\n=== Testing Peek at Tail ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(list.Peek(3, result), "Peek at tail succeeds");
    assert_test(result == 3, "Correct value returned");
    assert_test(list.Size() == 3, "Size unchanged after peek");
}

void test_peek_in_middle() {
    cout << "\n=== Testing Peek in Middle ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(list.Peek(2, result), "Peek in middle succeeds");
    assert_test(result == 2, "Correct value returned");
    assert_test(list.Size() == 3, "Size unchanged after peek");
}

void test_peek_non_existent() {
    cout << "\n=== Testing Peek Non-existent Element ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    assert_test(!list.Peek(99, result), "Peek non-existent element fails");
}

// ============================================================================
// SIZE TESTS
// ============================================================================

void test_size_empty() {
    cout << "\n=== Testing Size on Empty List ===" << endl;

    List342<int> list;
    assert_test(list.Size() == 0, "Empty list has size 0");
}

void test_size_after_operations() {
    cout << "\n=== Testing Size After Various Operations ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3, result;

    list.Insert(&a);
    assert_test(list.Size() == 1, "Size is 1 after one insert");

    list.Insert(&b);
    assert_test(list.Size() == 2, "Size is 2 after two inserts");

    list.Insert(&c);
    assert_test(list.Size() == 3, "Size is 3 after three inserts");

    list.Remove(2, result);
    assert_test(list.Size() == 2, "Size is 2 after one remove");

    list.Insert(&a);  // duplicate
    assert_test(list.Size() == 2, "Size unchanged after duplicate insert");
}

// ============================================================================
// DELETELIST TESTS
// ============================================================================

void test_delete_empty_list() {
    cout << "\n=== Testing DeleteList on Empty List ===" << endl;

    List342<int> list;
    list.DeleteList();
    assert_test(list.Size() == 0, "Empty list remains size 0 after delete");
}

void test_delete_non_empty_list() {
    cout << "\n=== Testing DeleteList on Non-empty List ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    list.DeleteList();
    assert_test(list.Size() == 0, "List is empty after DeleteList");

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "", "Deleted list outputs nothing");
}

void test_delete_and_reuse() {
    cout << "\n=== Testing Delete and Reuse List ===" << endl;

    List342<int> list;
    int a = 1, b = 2;
    list.Insert(&a);
    list.DeleteList();

    assert_test(list.Insert(&b), "Can insert after DeleteList");
    assert_test(list.Size() == 1, "Size is 1 after reuse");
}

// ============================================================================
// MERGE TESTS
// ============================================================================

void test_merge_with_self() {
    cout << "\n=== Testing Merge with Self ===" << endl;

    List342<int> list;
    int a = 1, b = 2;
    list.Insert(&a);
    list.Insert(&b);

    assert_test(!list.Merge(list), "Merge with self fails");
    assert_test(list.Size() == 2, "Size unchanged after self-merge attempt");
}

void test_merge_empty_into_empty() {
    cout << "\n=== Testing Merge Empty into Empty ===" << endl;

    List342<int> list1, list2;
    assert_test(list1.Merge(list2), "Merge empty into empty succeeds");
    assert_test(list1.Size() == 0, "Result is empty");
    assert_test(list2.Size() == 0, "Source is empty");
}

void test_merge_empty_into_non_empty() {
    cout << "\n=== Testing Merge Empty into Non-empty ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2;
    list1.Insert(&a);
    list1.Insert(&b);

    assert_test(list2.Merge(list1), "Merge succeeds");
    assert_test(list2.Size() == 2, "Target has 2 elements");
    assert_test(list1.Size() == 0, "Source is empty after merge");
}

void test_merge_non_empty_into_empty() {
    cout << "\n=== Testing Merge Non-empty into Empty ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2;
    list1.Insert(&a);
    list1.Insert(&b);

    int size_before = list1.Size();
    assert_test(list1.Merge(list2), "Merge succeeds");
    assert_test(list1.Size() == size_before, "Target size unchanged");
    assert_test(list2.Size() == 0, "Source is empty");
}

void test_merge_no_duplicates() {
    cout << "\n=== Testing Merge with No Duplicates ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 3, c = 2, d = 4;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);

    assert_test(list1.Merge(list2), "Merge succeeds");
    assert_test(list1.Size() == 4, "Merged list has 4 elements");
    assert_test(list2.Size() == 0, "Source list is empty");

    ostringstream oss;
    oss << list1;
    assert_test(oss.str() == "1234", "Merged list is sorted");
}

void test_merge_with_duplicates() {
    cout << "\n=== Testing Merge with Duplicates ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 3, c = 2, d = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);

    assert_test(list1.Merge(list2), "Merge succeeds");
    assert_test(list1.Size() == 3, "Merged list has 3 elements (duplicate rejected)");
    assert_test(list2.Size() == 0, "Source list is empty");

    ostringstream oss;
    oss << list1;
    assert_test(oss.str() == "123", "Merged list is sorted without duplicates");
}

void test_merge_interleaved() {
    cout << "\n=== Testing Merge with Interleaved Values ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 3, c = 5, d = 2, e = 4, f = 6;
    list1.Insert(&a);
    list1.Insert(&b);
    list1.Insert(&c);
    list2.Insert(&d);
    list2.Insert(&e);
    list2.Insert(&f);

    assert_test(list1.Merge(list2), "Merge succeeds");
    assert_test(list1.Size() == 6, "Merged list has 6 elements");

    ostringstream oss;
    oss << list1;
    assert_test(oss.str() == "123456", "Interleaved values merged correctly");
}

// ============================================================================
// BUILDLIST TESTS
// ============================================================================

void test_buildlist_nonexistent_file() {
    cout << "\n=== Testing BuildList with Non-existent File ===" << endl;

    List342<int> list;
    assert_test(!list.BuildList("nonexistent_file.txt"), "BuildList fails for non-existent file");
    assert_test(list.Size() == 0, "List remains empty");
}

void test_buildlist_valid_file() {
    cout << "\n=== Testing BuildList with Valid File ===" << endl;

    // create test file
    ofstream out("test_data.txt");
    out << "5 3 7 1 9";
    out.close();

    List342<int> list;
    assert_test(list.BuildList("test_data.txt"), "BuildList succeeds");
    assert_test(list.Size() == 5, "List has 5 elements");

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "13579", "Elements sorted correctly from file");

    // cleanup
    remove("test_data.txt");
}

void test_buildlist_with_duplicates() {
    cout << "\n=== Testing BuildList with Duplicate Values ===" << endl;

    // create test file with duplicates
    ofstream out("test_duplicates.txt");
    out << "5 3 7 3 5 1";
    out.close();

    List342<int> list;
    assert_test(list.BuildList("test_duplicates.txt"), "BuildList succeeds");
    assert_test(list.Size() == 4, "List has 4 unique elements");

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "1357", "Duplicates rejected from file");

    // cleanup
    remove("test_duplicates.txt");
}

void test_buildlist_empty_file() {
    cout << "\n=== Testing BuildList with Empty File ===" << endl;

    // create empty file
    ofstream out("test_empty.txt");
    out.close();

    List342<int> list;
    assert_test(list.BuildList("test_empty.txt"), "BuildList succeeds on empty file");
    assert_test(list.Size() == 0, "List remains empty");

    // cleanup
    remove("test_empty.txt");
}

// ============================================================================
// OPERATOR TESTS
// ============================================================================

void test_operator_plus() {
    cout << "\n=== Testing operator+ ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 3, c = 2, d = 4;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);

    List342<int> result = list1 + list2;
    assert_test(result.Size() == 4, "Result has 4 elements");
    assert_test(list1.Size() == 2, "Original list1 unchanged");
    assert_test(list2.Size() == 2, "Original list2 unchanged");

    ostringstream oss;
    oss << result;
    assert_test(oss.str() == "1234", "Result is sorted");
}

void test_operator_plus_with_duplicates() {
    cout << "\n=== Testing operator+ with Duplicates ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 3, c = 2, d = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);

    List342<int> result = list1 + list2;
    assert_test(result.Size() == 3, "Result has 3 elements (duplicate rejected)");

    ostringstream oss;
    oss << result;
    assert_test(oss.str() == "123", "Result sorted without duplicates");
}

void test_operator_plus_equals() {
    cout << "\n=== Testing operator+= ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 3, c = 2, d = 4;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);

    list1 += list2;
    assert_test(list1.Size() == 4, "list1 has 4 elements after +=");
    assert_test(list2.Size() == 2, "list2 unchanged");

    ostringstream oss;
    oss << list1;
    assert_test(oss.str() == "1234", "list1 sorted after +=");
}

void test_operator_plus_equals_self() {
    cout << "\n=== Testing operator+= with Self ===" << endl;

    List342<int> list;
    int a = 1, b = 2;
    list.Insert(&a);
    list.Insert(&b);

    list += list;
    assert_test(list.Size() == 2, "Size unchanged after self +=");
}

void test_operator_assignment() {
    cout << "\n=== Testing operator= ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2, c = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list1.Insert(&c);

    list2 = list1;
    assert_test(list2.Size() == 3, "Assigned list has correct size");
    assert_test(list1 == list2, "Lists are equal after assignment");

    // verify deep copy
    int d = 4;
    list1.Insert(&d);
    assert_test(list1.Size() == 4, "Original list modified");
    assert_test(list2.Size() == 3, "Assigned list independent");
}

void test_operator_assignment_self() {
    cout << "\n=== Testing operator= with Self ===" << endl;

    List342<int> list;
    int a = 1, b = 2;
    list.Insert(&a);
    list.Insert(&b);

    list = list;
    assert_test(list.Size() == 2, "Size unchanged after self-assignment");

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "12", "Content unchanged after self-assignment");
}

void test_operator_assignment_chain() {
    cout << "\n=== Testing operator= Chain Assignment ===" << endl;

    List342<int> list1, list2, list3;
    int a = 1, b = 2;
    list1.Insert(&a);
    list1.Insert(&b);

    list3 = list2 = list1;
    assert_test(list2.Size() == 2, "list2 has correct size");
    assert_test(list3.Size() == 2, "list3 has correct size");
    assert_test(list1 == list2 && list2 == list3, "All lists equal");
}

void test_operator_equality() {
    cout << "\n=== Testing operator== ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2, c = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list1.Insert(&c);

    list2.Insert(&a);
    list2.Insert(&b);
    list2.Insert(&c);

    assert_test(list1 == list2, "Equal lists return true");
}

void test_operator_equality_empty() {
    cout << "\n=== Testing operator== with Empty Lists ===" << endl;

    List342<int> list1, list2;
    assert_test(list1 == list2, "Two empty lists are equal");
}

void test_operator_equality_different_size() {
    cout << "\n=== Testing operator== with Different Sizes ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2;
    list1.Insert(&a);
    list2.Insert(&a);
    list2.Insert(&b);

    assert_test(!(list1 == list2), "Lists with different sizes not equal");
}

void test_operator_equality_different_content() {
    cout << "\n=== Testing operator== with Different Content ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2, c = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&a);
    list2.Insert(&c);

    assert_test(!(list1 == list2), "Lists with different content not equal");
}

void test_operator_inequality() {
    cout << "\n=== Testing operator!= ===" << endl;

    List342<int> list1, list2;
    int a = 1, b = 2, c = 3;
    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&a);
    list2.Insert(&c);

    assert_test(list1 != list2, "Different lists return true for !=");

    list2.DeleteList();
    list2.Insert(&a);
    list2.Insert(&b);
    assert_test(!(list1 != list2), "Equal lists return false for !=");
}

void test_operator_output() {
    cout << "\n=== Testing operator<< ===" << endl;

    List342<int> list;
    int a = 1, b = 2, c = 3;
    list.Insert(&a);
    list.Insert(&b);
    list.Insert(&c);

    ostringstream oss;
    oss << list;
    assert_test(oss.str() == "123", "Output operator produces correct format");
}

// ============================================================================
// CHILD CLASS TESTS
// ============================================================================

void test_child_class_basic() {
    cout << "\n=== Testing with Child Class ===" << endl;

    List342<Child> list;
    Child c1("Alice", "Smith", 10);
    Child c2("Bob", "Jones", 12);
    Child c3("Charlie", "Brown", 11);

    list.Insert(&c1);
    list.Insert(&c2);
    list.Insert(&c3);

    assert_test(list.Size() == 3, "Child list has 3 elements");
}

void test_child_class_sorting() {
    cout << "\n=== Testing Child Class Sorting ===" << endl;

    List342<Child> list;
    Child c1("Alice", "Smith", 10);
    Child c2("Bob", "Jones", 12);
    Child c3("Charlie", "Brown", 11);

    list.Insert(&c1);
    list.Insert(&c2);
    list.Insert(&c3);

    ostringstream oss;
    oss << list;
    string output = oss.str();

    // Brown should come before Jones, which comes before Smith
    assert_test(output.find("Brown") < output.find("Jones"), "Brown comes before Jones");
    assert_test(output.find("Jones") < output.find("Smith"), "Jones comes before Smith");
}

void test_child_class_duplicates() {
    cout << "\n=== Testing Child Class Duplicates ===" << endl;

    List342<Child> list;
    Child c1("Alice", "Smith", 10);
    Child c2("Alice", "Smith", 10);

    assert_test(list.Insert(&c1), "First insert succeeds");
    assert_test(!list.Insert(&c2), "Duplicate insert fails");
    assert_test(list.Size() == 1, "Size is 1 after duplicate attempt");
}

void test_child_class_operations() {
    cout << "\n=== Testing Child Class Operations ===" << endl;

    List342<Child> list;
    Child c1("Alice", "Smith", 10);
    Child c2("Bob", "Jones", 12);
    Child result;

    list.Insert(&c1);
    list.Insert(&c2);

    assert_test(list.Peek(c1, result), "Peek succeeds");
    assert_test(result == c1, "Correct child returned from Peek");

    assert_test(list.Remove(c1, result), "Remove succeeds");
    assert_test(result == c1, "Correct child returned from Remove");
    assert_test(list.Size() == 1, "Size is 1 after remove");
}

// ============================================================================
// EDGE CASES AND STRESS TESTS
// ============================================================================

void test_single_element_operations() {
    cout << "\n=== Testing Single Element Operations ===" << endl;

    List342<int> list;
    int a = 5, result;

    list.Insert(&a);
    assert_test(list.Peek(5, result), "Peek single element");
    assert_test(result == 5, "Correct value from peek");

    List342<int> list2;
    list2 = list;
    assert_test(list2.Size() == 1, "Assignment of single element list");

    List342<int> list3(list);
    assert_test(list3.Size() == 1, "Copy construction of single element list");
}

void test_alternating_operations() {
    cout << "\n=== Testing Alternating Insert/Remove ===" << endl;

    List342<int> list;
    int vals[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int result;

    for (int i = 0; i < 10; i++) {
        list.Insert(&vals[i]);
        if (i % 2 == 1) {
            list.Remove(vals[i-1], result);
        }
    }

    assert_test(list.Size() == 5, "Alternating operations yield correct size");
}

void test_multiple_merges() {
    cout << "\n=== Testing Multiple Sequential Merges ===" << endl;

    List342<int> list1, list2, list3;
    int a = 1, b = 4, c = 2, d = 5, e = 3, f = 6;

    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);
    list3.Insert(&e);
    list3.Insert(&f);

    list1.Merge(list2);
    list1.Merge(list3);

    assert_test(list1.Size() == 6, "Multiple merges produce correct size");
    assert_test(list2.Size() == 0, "list2 empty after merge");
    assert_test(list3.Size() == 0, "list3 empty after merge");
}

void test_operator_combinations() {
    cout << "\n=== Testing Operator Combinations ===" << endl;

    List342<int> list1, list2, list3;
    int a = 1, b = 2, c = 3, d = 4;

    list1.Insert(&a);
    list1.Insert(&b);
    list2.Insert(&c);
    list2.Insert(&d);

    list3 = list1 + list2;
    list3 += list1;

    assert_test(list3.Size() == 4, "Combined operators produce correct size");

    ostringstream oss;
    oss << list3;
    assert_test(oss.str() == "1234", "Combined operators maintain sorted order");
}

void test_destructor_cleanup() {
    cout << "\n=== Testing Destructor Cleanup ===" << endl;

    {
        List342<int> list;
        int a = 1, b = 2, c = 3;
        list.Insert(&a);
        list.Insert(&b);
        list.Insert(&c);
        // destructor called here
    }

    assert_test(true, "Destructor completes without errors");
}

void test_build_and_merge() {
    cout << "\n=== Testing BuildList and Merge ===" << endl;

    // create test file
    ofstream out("test_merge.txt");
    out << "5 3 7";
    out.close();

    List342<int> list1, list2;
    int a = 1, b = 9;
    list1.Insert(&a);
    list1.Insert(&b);

    list2.BuildList("test_merge.txt");
    list1.Merge(list2);

    assert_test(list1.Size() == 5, "BuildList and Merge produce correct size");

    ostringstream oss;
    oss << list1;
    assert_test(oss.str() == "13579", "BuildList and Merge maintain order");

    // cleanup
    remove("test_merge.txt");
}

// ============================================================================
// MAIN TEST RUNNER
// ============================================================================

int main() {
    cout << "========================================" << endl;
    cout << "  LIST342 COMPREHENSIVE TEST SUITE" << endl;
    cout << "========================================" << endl;

    // Constructor tests
    test_default_constructor();
    test_copy_constructor();
    test_copy_constructor_empty();

    // Insert tests
    test_insert_into_empty();
    test_insert_at_beginning();
    test_insert_at_end();
    test_insert_in_middle();
    test_insert_duplicates();
    test_insert_nullptr();
    test_insert_many_elements();
    test_insert_negative_numbers();

    // Remove tests
    test_remove_from_empty();
    test_remove_from_head();
    test_remove_from_tail();
    test_remove_from_middle();
    test_remove_non_existent();
    test_remove_last_element();
    test_remove_all_elements();

    // Peek tests
    test_peek_empty_list();
    test_peek_at_head();
    test_peek_at_tail();
    test_peek_in_middle();
    test_peek_non_existent();

    // Size tests
    test_size_empty();
    test_size_after_operations();

    // DeleteList tests
    test_delete_empty_list();
    test_delete_non_empty_list();
    test_delete_and_reuse();

    // Merge tests
    test_merge_with_self();
    test_merge_empty_into_empty();
    test_merge_empty_into_non_empty();
    test_merge_non_empty_into_empty();
    test_merge_no_duplicates();
    test_merge_with_duplicates();
    test_merge_interleaved();

    // BuildList tests
    test_buildlist_nonexistent_file();
    test_buildlist_valid_file();
    test_buildlist_with_duplicates();
    test_buildlist_empty_file();

    // Operator tests
    test_operator_plus();
    test_operator_plus_with_duplicates();
    test_operator_plus_equals();
    test_operator_plus_equals_self();
    test_operator_assignment();
    test_operator_assignment_self();
    test_operator_assignment_chain();
    test_operator_equality();
    test_operator_equality_empty();
    test_operator_equality_different_size();
    test_operator_equality_different_content();
    test_operator_inequality();
    test_operator_output();

    // Child class tests
    test_child_class_basic();
    test_child_class_sorting();
    test_child_class_duplicates();
    test_child_class_operations();

    // Edge cases and stress tests
    test_single_element_operations();
    test_alternating_operations();
    test_multiple_merges();
    test_operator_combinations();
    test_destructor_cleanup();
    test_build_and_merge();

    // Summary
    cout << "\n========================================" << endl;
    cout << "  TEST SUMMARY" << endl;
    cout << "========================================" << endl;
    cout << "Tests Passed: " << tests_passed << endl;
    cout << "Tests Failed: " << tests_failed << endl;
    cout << "Total Tests:  " << (tests_passed + tests_failed) << endl;

    if (tests_failed == 0) {
        cout << "\nALL TESTS PASSED!" << endl;
    } else {
        cout << "\nSOME TESTS FAILED!" << endl;
    }
    cout << "========================================" << endl;

    return tests_failed;
}
