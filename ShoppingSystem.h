#pragma once

#include <deque>
#include <iostream>
#include <limits>
#include <string>
#include <utility>

// 顾客类：管理顾客的注册信息、账户信息及密码修改
class Customer {
private:
    std::string account;    // 顾客账户（私有，仅内部访问）
    std::string password;   // 顾客密码（私有，仅内部访问）
    std::string name;       // 顾客姓名（注册时需提供）
    std::string phone;      // 顾客手机号（注册时需提供，用于身份辅助）
    std::string address;    // 顾客收货地址（注册时需提供）

public:
    // 构造函数：注册时初始化顾客所有信息
    Customer(std::string acc, std::string pwd, std::string nm, std::string ph, std::string addr)
        : account(std::move(acc)), password(std::move(pwd)), name(std::move(nm)),
          phone(std::move(ph)), address(std::move(addr)) {}

    // 获取账户名（供外部验证登录使用）
    std::string getAccount() const { return account; }

    // 验证密码（供登录时匹配密码使用）
    bool checkPassword(const std::string& inputPwd) const {
        return password == inputPwd;
    }

    // 修改密码（需先验证原密码，确保安全性）
    bool changePassword(const std::string& oldPwd, const std::string& newPwd) {
        if (checkPassword(oldPwd)) {
            password = newPwd;
            return true;
        }
        return false;
    }

    // 显示顾客信息（可选，用于测试时确认数据保存）
    void showInfo() const {
        std::cout << "\n=== 顾客信息 ===" << std::endl;
        std::cout << "账户：" << account << std::endl;
        std::cout << "姓名：" << name << std::endl;
        std::cout << "手机号：" << phone << std::endl;
        std::cout << "收货地址：" << address << std::endl;
    }
};

// 管理员类：管理管理员账户（预设）及登录验证
class Admin {
private:
    std::string adminAccount;  // 管理员账户（私有）
    std::string adminPassword; // 管理员密码（私有）

public:
    // 构造函数：预设管理员账户密码（固定，符合需求）
    Admin(std::string acc = "admin", std::string pwd = "admin123")
        : adminAccount(std::move(acc)), adminPassword(std::move(pwd)) {}

    // 管理员登录验证：匹配账户密码，返回是否成功
    bool login(const std::string& inputAcc, const std::string& inputPwd) const {
        return (adminAccount == inputAcc) && (adminPassword == inputPwd);
    }

    // 获取管理员账户（供外部提示使用）
    std::string getAdminAccount() const { return adminAccount; }
};

// 系统工具类：管理顾客列表、提供注册/登录等公共功能（单例，确保系统唯一）
class ShoppingSystem {
private:
    // 使用 deque：在尾部注册新顾客时不会使已有 Customer 的指针/引用失效
    std::deque<Customer> customerList;
    Admin systemAdmin; // 系统唯一管理员

    // 私有构造函数：防止外部创建多个系统实例
    ShoppingSystem() = default;

public:
    // 禁止拷贝构造和赋值（避免多实例）
    ShoppingSystem(const ShoppingSystem&) = delete;
    ShoppingSystem& operator=(const ShoppingSystem&) = delete;

    // 获取系统唯一实例（Meyers 单例：由运行时自动构造与析构，无泄漏、无悬空指针）
    static ShoppingSystem* getInstance() {
        static ShoppingSystem instance;
        return &instance;
    }

    // 顾客注册：检查账户唯一性，创建新顾客并加入列表
    bool customerRegister(const std::string& acc, const std::string& pwd,
                          const std::string& nm, const std::string& ph, const std::string& addr) {
        // 先检查账户是否已存在
        for (const auto& cust : customerList) {
            if (cust.getAccount() == acc) {
                std::cout << "错误：该账户名已被注册！" << std::endl;
                return false;
            }
        }
        // 账户唯一则创建新顾客
        customerList.emplace_back(acc, pwd, nm, ph, addr);
        std::cout << "注册成功！可使用该账户登录。" << std::endl;
        return true;
    }

    // 顾客登录：根据账户密码查找匹配的顾客，返回指针（nullptr 表示登录失败）
    Customer* customerLogin(const std::string& acc, const std::string& pwd) {
        for (auto& cust : customerList) {
            if (cust.getAccount() == acc && cust.checkPassword(pwd)) {
                std::cout << "登录成功！欢迎您，" << acc << "！" << std::endl;
                return &cust;
            }
        }
        std::cout << "登录失败：账户名或密码错误！" << std::endl;
        return nullptr;
    }

    // 管理员登录：调用管理员类的验证方法
    bool adminLogin(const std::string& acc, const std::string& pwd) {
        if (systemAdmin.login(acc, pwd)) {
            std::cout << "管理员登录成功！进入后台管理界面。" << std::endl;
            return true;
        }
        std::cout << "管理员登录失败：账户名或密码错误！" << std::endl;
        return false;
    }

    // 获取管理员预设账户（供登录提示使用）
    std::string getPresetAdminAccount() const {
        return systemAdmin.getAdminAccount();
    }
};

// 工具函数：清空输入缓冲区（解决 cin 后 getline 读取空行问题）
// 在流已失败或已到 EOF 时安全返回，避免卡死或无限循环
inline void clearInputBuffer() {
    if (std::cin.eof()) {
        return;
    }
    if (!std::cin) {
        std::cin.clear();
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
