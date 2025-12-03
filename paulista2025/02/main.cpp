#include <stdio.h>
#include <iostream>
using namespace std;

int main(int argc, char** argv){
    int n, m, k;

    cin >> n >> m >> k;

    cout << "n,m,k\n";
    cout << n << m << k << '\n';

    for(int i = 0; i < m; i++){
        int a, b, c;


        cin >> a >> b >> c;
        cout << "a,b,c\n";
        cout << a << b << c << '\n';
    }

    for(int i = 0; i < k; i++){
        int x;

        cin >> x;
        cout << "x\n";
        cout << x << '\n';
    }

    return 0;
}