#include "utils.h"
#include <vector>

std::vector<int> example::getA() {
    return this->a;
}
void example::setA_by_id(int id, int num) {
    this->a[id] = num;
}
int example::getA_by_id(int id) {
    return this->a[id];
}
int example::add(int a, int b) {
    return a + b;
}