#include <iostream>

using namespace std;

int double_num(int x) {
        return  x * 2;
    }


int main() {
    cout << "Enter a number: \n";

    int x{};
    
    cin >> x;



    cout << "Double that number is: " << double_num(x);



}