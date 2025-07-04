#include<iostream>
#include<string>
#include<map>
#include <limits> 
#include <assert.h>
#include <fstream>
#include"RBTree.h"
#include <unordered_map>
#include <sstream>
#include <fstream>
#include "qrcodegen.hpp"
using namespace std;
using qrcodegen::QrCode;
struct person
{
    string name;
    string sex;
    string te;

    person()
    :name("")
    ,sex("")
    ,te("")
    {}
};

// 简单的用户信息结构体
struct User {
    std::string username;
    std::string password;
};

void display();
