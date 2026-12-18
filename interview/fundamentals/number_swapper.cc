/*
 * Goal: Swap two integer values using addition and subtraction, without an extra variable.
 * Example: a = 5, b = 10 become a = 10, b = 5; intermediate sums must fit in int.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 number_swapper.cc -o /tmp/number_swapper
 * Run: /tmp/number_swapper
 */
#include <iostream>

using namespace std;

int main()
{
    int a=5, b=10;
    cout<<"Before swap a= "<<a<<" b= "<<b<<endl;
    a=a+b; //a=15 (5+10)
    b=a-b; //b=5 (15-10)
    a=a-b; //a=10 (15-5)
    cout<<"After swap a= "<<a<<" b= "<<b<<endl;

return 0;

}
