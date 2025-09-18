extern "C" {
#include "udf.h"
} // 保证fluent udf的接口被extern "C"包括即可
#include <vector> //可以使用c++标准库
#include "utils.h"

example emp;

extern "C" {
DEFINE_ON_DEMAND(example) {
    int a = 1;
    int b = 2;
    int c = emp.add(a, b);
    auto vec = emp.getA(); // 可以调用类emample的方法，使用c++的auto
    vec.push_back(c);
    emp.setA_by_id(0, c);
    Message("vec[0]=%d, emp.a[0]=%d", vec[0], emp.getA_by_id(0));
}
}