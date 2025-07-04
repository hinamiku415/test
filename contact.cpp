#include "contact.h"
#include <algorithm>

typedef map<string, person> PhoneBook;

// 联系人管理类
class contact
{
public:
    // 添加联系人
    bool addPerson(const person& p)
    {
        // 如果已存在同名联系人，返回false
        if (phonebook.find(p.name) != phonebook.end())
            return false;
        phonebook[p.name] = p;
        return true;
    }

    // 删除联系人
    bool removePerson(const string& name)
    {
        auto it = phonebook.find(name);
        if (it != phonebook.end())
        {
            phonebook.erase(it);
            return true;
        }
        return false;
    }

    // 查找联系人
    person* findPerson(string& name)
    {
        auto it = phonebook.find(name);
        if (it != phonebook.end())
            return &(it->second);
        return nullptr;
    }

    // 显示所有联系人
    void showAll() const
    {
        for (const auto& entry : phonebook)
        {
            cout << "Name: " << entry.second.name << ", Sex: " << entry.second.sex << ", Tele: "<<entry.second.te;
            cout << endl;
        }
    }

    void modifyPerson(string& name)
    {
        person* p = findPerson(name);
        if (!p) {
            cout << "未找到联系人，无法修改！" << endl;
            return;
        }
        cout << "请输入姓名(仅限字母): ";
        cin >> p->name;
        if (p->name.empty() || !all_of(p->name.begin(), p->name.end(), ::isalpha)) {
            cout << "姓名只能包含字母！" << endl;
            return;
        }

        cout << "请输入性别(只能是nan或nv): ";
        cin >> p->sex;
        if (p->sex != "nan" && p->sex != "nv") {
            cout << "性别只能输入nan或nv！" << endl;
            return;
        }

        cout << "请输入电话(13位数字): ";
        cin >> p->te;
        if (p->te.length() != 13 || !all_of(p->te.begin(), p->te.end(), ::isdigit)) {
            cout << "电话必须为13位数字！" << endl;
            return;
        }
       
    }

   
    void saveToFile() const 
    {
        std::ofstream ofs("contact.txt");
        if (!ofs) 
        {
            cout << "无法打开文件进行保存！" << endl;
            return;
        }

        // 写入联系人数量
        ofs << phonebook.size() << endl;

        // 遍历并写入每个联系人的信息
        for (const auto& p : phonebook) 
        {  
            // 写入姓名和性别
            ofs << p.second.name << endl;
            ofs << p.second.sex << endl;
            ofs << p.second.te << endl;

            ofs << endl;  // 每个联系人信息后换行
        }
        ofs.close();
        cout << "联系人数据保存成功！共保存 " << phonebook.size() << " 个联系人。" << endl;
    }

    void loadFromFile() 
    {
        std::ifstream ifs("contact.txt");
        if (!ifs) 
        {
            cout << "无法打开文件进行读取！可能是文件不存在。" << endl;
            return;
        }

        // 清空现有联系人（避免重复添加）
        phonebook.clear();

        // 读取联系人数量
        size_t count;
        ifs >> count;
        ifs.ignore();  // 忽略联系人数量后的换行符

        // 读取每个联系人的信息
        for (size_t i = 0; i < count; ++i) {
            person p;
            
            // 读取姓名和性别
            std::getline(ifs, p.name);
            std::getline(ifs, p.sex);
            std::getline(ifs, p.te);
            
            // 忽略空行（每个联系人信息后的换行）
            std::string emptyLine;
            std::getline(ifs, emptyLine);

            // 添加到phonebook（使用姓名作为键）
            phonebook[p.name] = p;
        }

        ifs.close();
        cout << "联系人数据读取成功！共读取 " << count << " 个联系人。" << endl;
    }

    // 导出所有联系人为二维码内容字符串
    std::string exportToQRCodeString() const
    {
        std::ostringstream oss;
        for (const auto& entry : phonebook)
        {
            // 每个联系人一行，字段用 | 分隔
            oss << entry.second.name << "|" << entry.second.sex << "|" << entry.second.te << "\n";
        }
        return oss.str();
    }


private:
    PhoneBook phonebook;
};



void display()
{
    cout << "1. 添加联系人" << endl;
    cout << "2. 删除联系人" << endl;
    cout << "3. 查找联系人" << endl;
    cout << "4. 显示所有联系人" << endl;
    cout << "5. 修改联系人" << endl;
    cout << "6. 注册新用户" << endl;
    cout << "7. 输出二维码字符串" << endl;
    cout << "0. 退出" << endl;
    cout << "请选择操作: ";
}



// 用户管理类
class UserManager {
public:
    // 注册新用户
    bool registerUser(const std::string& username, const std::string& password) {
        if (users.find(username) != users.end())
            return false; // 用户已存在
        users[username] = {username, password};
        return true;
    }

    // 验证用户名和密码
    bool login(const std::string& username, const std::string& password) {
        auto it = users.find(username);
        if (it != users.end() && it->second.password == password)
            return true;
        return false;
    }

    

private:
    std::unordered_map<std::string, User> users;
};

UserManager userManager;


// 注册函数
void registerUser(UserManager &userManager)
{   
    std::string username, password;
    cout << "请输入注册用户名: ";
    cin >> username;
    cout << "请输入注册密码: ";
    cin >> password;
    if (userManager.registerUser(username, password)) 
    {
        cout << "注册成功！" << endl;
    } 
    else 
    {
        cout << "用户名已存在，注册失败！" << endl;
    }
}

void process(contact& myContact)
{
      person p;
        cout << "请输入姓名(仅限字母): ";
        cin >> p.name;
        if (p.name.empty() || !all_of(p.name.begin(), p.name.end(), ::isalpha)) {
            cout << "姓名只能包含字母！" << endl;
            return;
        }

        cout << "请输入性别(只能是nan或nv): ";
        cin >> p.sex;
        if (p.sex != "nan" && p.sex != "nv") {
            cout << "性别只能输入nan或nv！" << endl;
            return;
        }

        cout << "请输入电话(13位数字): ";
        cin >> p.te;
        if (p.te.length() != 13 || !all_of(p.te.begin(), p.te.end(), ::isdigit)) {
            cout << "电话必须为13位数字！" << endl;
            return;
        }

    if (myContact.addPerson(p))
        cout << "添加成功！" << endl;
    else
        cout << "联系人已存在！" << endl;
}

void contactInterface(int choice, contact& myContact) 
{
    if (choice == 1) 
    {
       process(myContact);
    }

    else if (choice == 2)
    {
        string name;
        cout << "请输入要删除的联系人姓名: ";
        cin >> name;
        if (myContact.removePerson(name))
            cout << "删除成功！" << endl;
        else
            cout << "未找到联系人！" << endl;
    } 
    else if (choice == 3) 
    {
        string name;
        cout << "请输入要查找的联系人姓名: ";
        cin >> name;
        person* p = myContact.findPerson(name);
        if (p)
        {
            cout << "姓名: " << p->name << ", 性别: " << p->sex << ", 电话: "<< p->te;
            cout << endl;
        } else
        {
            cout << "未找到联系人！" << endl;
        }
    } 
    else if (choice == 4)
    {
        myContact.showAll();
    } 
    else if (choice == 5)
    {
        string name;
        cout<<"输入你要修改的人"<<endl;
        cin>>name;
        myContact.modifyPerson(name);
    } 
    else if (choice == 6)
    {
        registerUser(userManager);
    } 
    else if (choice == 7)
    {
        std::string qrString = myContact.exportToQRCodeString();
        cout << "二维码字符串内容如下：" << endl;
        cout << qrString;
        std::ofstream qrFile("phonebook_qr.txt");
        if (qrFile) {
            qrFile << qrString;
            qrFile.close();
            cout << "二维码字符串已保存到 phonebook_qr.txt 文件中。" << endl;
        } else {
            cout << "无法保存二维码字符串到文件！" << endl;
        }
    

        std::ifstream qrInput("phonebook_qr.txt");
        if (qrInput) {
            std::stringstream buffer;
            buffer << qrInput.rdbuf();
            std::string qrContent = buffer.str();
            qrInput.close();

            // 生成二维码
            QrCode qr = QrCode::encodeText(qrContent.c_str(), QrCode::Ecc::LOW);

            // // 输出二维码到控制台（文本形式）
            // int border = 2;
            // for (int y = -border; y < qr.getSize() + border; y++) {
            // for (int x = -border; x < qr.getSize() + border; x++) {
            //     cout << (qr.getModule(x, y) ? "##" : "  ");
            // }
            // cout << endl;
            // }
            cout<<"生成成功"<<endl;

            // 保存二维码为文本形式到test1文件夹
          try {
                std::string txtPath = "qr_code.txt";
                std::ofstream imgOut(txtPath);
                if (imgOut) {
                    int border = 2;
                    for (int y = -border; y < qr.getSize() + border; y++) {
                        for (int x = -border; x < qr.getSize() + border; x++) {
                            // 使用两个半角字符（如"██"和"  "）保证宽高比例一致
                            imgOut << (qr.getModule(x, y) ? "██" : "  ");
                        }
                        imgOut << std::endl;
                    }
                    imgOut.close();
                    cout << "二维码文本已保存到 " << txtPath << endl;
                } else {
                    cout << "无法保存二维码文本到 " << txtPath << endl;
                }
            } catch (const std::exception& e) {
                cout << "保存二维码文本时发生错误: " << e.what() << endl;
            }
        }
    } 
    else if (choice == 0)
    {
        cout << "退出" << endl;
    }
    else
    {
        cout << "无效操作！" << endl;
    }
}


int main()
{
    contact myContact;
    int key = 0;
   // registerUser(userManager);
    myContact.loadFromFile(); //执行自动加载
    do { 
        display();
        cin>>key;
        if (cin.fail()) {
            cin.clear();  // 清除错误标志
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 丢弃缓冲区中所有内容
            continue;  // 跳过本次循环，重新显示菜单
        }
        if (key != 0)
            contactInterface(key, myContact);
    } while (key != 0);

    myContact.saveToFile();//执行自动保存

    cout<<"保存成功"<<endl;

    return 0;
}
