#include <stdio.h>
#include <iostream>
using namespace std;


bool calc(int x, int y){

    if(x >= -200 && x <= -100 && y >= 0 && (y <= (x + 200))){
        return true;
    }

    if(x >= -100 && x <= 0 && y >= 0 && y <= 100){
        return true;
    }

    if(x >= 0 && x <= 100 && y >= 0 && (y <= (100 - x))){
        return true;
    }

    if(x <= 200 && x >= 100 && y <= 0 && (y >= (x - 200))){
        return true;
    }

    if(x <= 100 && x >= 0 && y <= 0 && y >= -100){
        return true;
    }

    if(x <= 0 && x >= -100 && y <= 0 && (y >= (x - 100))){
        return true;
    }

    return false;
}


int main(int argc, char** argv){
    int n;

    cin >> n;

    for(int i = 0; i < n; i++){
        int x, y;

        cin >> x >> y;
        cout << (calc(x,y) ? "S" : "N") << "\n";
    }

    return 0;
}
