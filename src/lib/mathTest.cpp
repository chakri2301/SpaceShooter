#include "math.h"

int main() {
    matrix3 m1(1);
    matrix3 m2(0);
    m1 *= m2;
    m1.print();
}