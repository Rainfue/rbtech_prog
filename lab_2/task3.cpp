#include <iostream>

using namespace std;

int main()
{
    int a = 25;
    int b = 10;
    int temp = 0;

    cout << "a = " << a << ", " << "b = " << b << endl;
    
    temp = b;
    b = a;
    a = temp;
    
    cout << "a = " << a << ", " << "b = " << b << endl;

    return 0;
    
}

 
