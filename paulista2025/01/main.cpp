#include <stdio.h>
#include <iostream>
using namespace std;

int main(int argc, char** argv){
    int t, a, b, c;

    cin >> t >> a >> b >> c;

    int ok = t >= a + b + c;
    cout << (ok ? 'S' : 'N' )<< '\n';
    return 0;
}