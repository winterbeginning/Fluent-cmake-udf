#pragma once
#include <vector>

class example {
private:
    std::vector<int> a;

public:
    std::vector<int> getA();
    void setA_by_id(int id, int num);
    int getA_by_id(int id);
    int add(int a, int b);
};