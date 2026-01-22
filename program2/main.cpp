#include <iostream>
#include <string>
#include <climits>
#include <vector>


using namespace std;

string Catalan(int n);
long long CatalanHelper(int n);

vector<long long> storage; // dynamic programming/memoization to speedup recursive soluion

// int argc = number of inputs including file,
// argv will have array of inputs including file
int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Please Enter One Number!" << endl;
    }
    int n = atoi(argv[argc - 1]); // converting string to integer
    cout << Catalan(n) << endl; // from args
    return 0;
}

//Program will be built and tested with a variety of integer inputs including
//negative and large inputs. The program should gracefully handle all cases.


string Catalan(int n) {
    // deals with negative cases
    if (n < 0) {
        return "Negative Number, Pass Positive Number In";
    }

    // Initialize memo vector with size n+1, filled with -1 (indicating not computed)
    storage.assign(n + 1, -1);

    long long result = CatalanHelper(n);

    if (result == -1) {
        return "Number Too Big, Pass Smaller Number In";
    }

    // return as string so not required to return number
    // when number too big or negative
    return std::to_string(result);
}

long long CatalanHelper(int n) {
    // base-cases
    if (n == 0 || n == 1) {
        return 1;
    }

    // checking if vector has already computed value
    if (storage[n] != -1) {
        return storage[n];
    }

    long long result = 0;

    // recursive catalan formula
    for (int i = 0; i < n; i++) {
        long long left = CatalanHelper(i);
        long long right = CatalanHelper(n - 1 - i);

        // checking for integer overflow
        if (left > LLONG_MAX / right) {
            return -1;
        }

        long long product = left * right;

        // checking for overflow
        if (result > LLONG_MAX - product) {
            return -1;
        }

        result += product;
    }


    storage[n] = result; //storing value for future use

    return result;
}