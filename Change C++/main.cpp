//
//  main.cpp
//  Change C++
//
//  Created by Phil on 12/21/24.
//

#include <iostream>
int main(int argc, const char * argv[]) {
    int c(0);
    for (int h=0; h<=100; h+=50) {
        for (int q=0; q<=100; q+=25) {
            for (int d=0; d<=100; d+=10) {
                for (int n=0; n<=100; n+=5) {
                    for (int p=0; p<=100; p+=5) {
                        int sum(h+q+d+n+p);
                        if (sum==100) {
                            c++;
                        } else if (sum>100) {
                            p = 105;
                        }
                    }
                }
            }
        }
    }
    std::cout << "There are " << c
    << " ways to make change for a buck."
    << std::endl;
    return 0;
}
