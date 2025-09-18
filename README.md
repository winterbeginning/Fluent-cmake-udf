# 使用CMake编译、调试Fluent UDF（可使用c++特性）

按如下目录结构摆放文件，并编辑CMakeLists.txt头部的设置信息。

```
/your_cas_folder:
├─ your_CAS.cas
│
└─/lib_name //自定义，编译完成后在fluent中输入这个库名就可以加载udf
    ├─/src
    │   ├─ your_udf.c //你的udf源文件
    │   ├─ CMakeLists.txt
    │   ├─/support
    │   └─/include  //额外的头文件
    └─/win64  //编译完成的libudf.dll存放目录
```

源项目说明(https://zhuanlan.zhihu.com/p/492619039), 适用于Windows平台下调试UDF。
修改版地址()
修改内容
1.可以添加多个源文件辅助编译，可在辅助源文件实现cpp类的编写并一同编译
2.一个cpp的源文件编译案例
3.编译器推荐使用msvc


