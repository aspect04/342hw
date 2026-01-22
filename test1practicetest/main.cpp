#include <iostream>
#include "Bird.h" // include bird.h
#include "complex_number.h"
#include <vector>

const int MAXBIRDS = 14;

Bird& LargestWingSpan(Bird* birds, const int& Length); // requires const keyword for const variable pass in
void insertionSort(vector<int>& arr);
int f(int h, int b);

int main()
{
   // Bird biggest, b[MAXBIRDS];
   //...some code assume is ok …
   // biggest = LargestWingSpan(b, MAXBIRDS);
/*    Complex_Number c1(2, 3);
    Complex_Number c2(4, 5);
    Complex_Number c3 = c1 * c2;
    cout << c3 << endl; // -7 + 22i
    Complex_Number c4(1.0, 1.0);
    c4*=c1;
    cout << c4 << endl; //-2 - 23i
*/
    vector <int> vec = {8, 3, 7, 2, 4};
    cout << sizeof(vec) << endl;
    for (int p = 0; p < vec.size(); p++) {
        cout << vec[p];
    }
    cout << "} " << endl;
    insertionSort(vec);

    cout << "{ ";
    for (int p = 0; p < vec.size(); p++) {
        cout << vec[p];
    }
    cout << "} " << endl;

}

void insertionSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        // Bubble current element backwards to correct position
        for (int j = i; j > 0 && arr[j] < arr[j - 1]; j--) {
            swap(arr[j], arr[j - 1]);
            cout << "{ ";
            for (int p = 0; p < n; p++) {
                cout << arr[p];
            }
            cout << "} " << endl;
        }
    }
}
int f(int h, int b) {
    if (h < 1 || b < 1) return -1;
    else if (h == 1) return 1;
    else return b * f(h - 1, b);
}

/*Bird& LargestWingSpan(Bird* birds, const int& Length) { // requires const keyword for const variable pass in
    int i;
    Bird bigBird("name"); // constructor doesn't exist
    bigBird = birds[i]; // i hasnt been initialized
    for (i = 1; i <= Length; i++) //causes array out of bounds
    {
        if (birds[i].WingSpan > bigBird.WingSpan) bigBird = birds[i];
    }
    return bigBird; // returns a open memory location since bigbird is destroyed at the end of the function, after
}*/