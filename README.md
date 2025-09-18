# 使用 CMake 编译和调试 Fluent UDF（支持 C++ 特性）

本项目可让你在 Fluent UDF 中使用 C++ 标准库和类，支持多源文件辅助编译。

---

## 目录结构示例

```
/your_cas_folder
├─ your_CAS.cas
│
└─ lib_name         # 自定义库名，编译后在 Fluent 中输入此名加载 UDF
    ├─ src
    │   ├─ your_udf.c      # 主 UDF 源文件
    │   ├─ CMakeLists.txt
    │   ├─ support/
    │   └─ include/        # 额外头文件
    └─ win64/              # 编译生成的 libudf.dll 存放目录
```

---

## 使用说明

1. 按上述结构放置文件，编辑 `CMakeLists.txt` 头部设置信息。  
2. 可添加多个辅助源文件（如 cpp 文件），实现 C++ 类并一同编译。  
3. UDF 源文件可直接调用 C++ 类和标准库（如 `std::vector`）。  
4. 推荐使用 MSVC 编译器。  

---

## 参考链接

- [原项目说明](https://zhuanlan.zhihu.com/p/492619039)（适用于 Windows 平台下调试 UDF）
- [修改版地址](https://github.com/winterbeginning/Fluent-cmake-udf)

---

## 修改内容

- 支持添加多个源文件辅助编译，可在辅助源文件实现 C++ 类
- 提供 C++ 源文件编译案例
- 优化源文件路径设置，可添加包含相对路径的源文件
- 推荐使用 MSVC 编译器


