#include "ShoppingSystem.h"

// 顾客密码修改流程：接收用户输入，调用Customer类方法
void changeCustomerPassword(Customer* currCust) {
    if (currCust == nullptr) {
        std::cout << "错误：请先登录！" << std::endl;
        return;
    }

    std::string oldPwd, newPwd, confirmPwd;
    std::cout << "\n=== 修改密码 ===" << std::endl;
    std::cout << "请输入原密码：";
    std::cin >> oldPwd;
    clearInputBuffer();

    // 验证原密码
    if (!currCust->checkPassword(oldPwd)) {
        std::cout << "原密码错误，修改失败！" << std::endl;
        return;
    }

    // 输入新密码并确认（避免输入错误）
    std::cout << "请输入新密码：";
    std::cin >> newPwd;
    std::cout << "请再次确认新密码：";
    std::cin >> confirmPwd;
    clearInputBuffer();

    if (newPwd != confirmPwd) {
        std::cout << "两次密码输入不一致，修改失败！" << std::endl;
        return;
    }

    // 调用Customer类方法修改密码
    if (currCust->changePassword(oldPwd, newPwd)) {
        std::cout << "密码修改成功！下次登录请使用新密码。" << std::endl;
    }
}

// 顾客注册流程：接收用户输入，调用ShoppingSystem类方法
void customerRegisterFlow(ShoppingSystem* system) {
    std::string acc, pwd, name, phone, addr;
    std::cout << "\n=== 顾客注册 ===" << std::endl;
    
    std::cout << "请输入账户名：";
    std::cin >> acc;
    clearInputBuffer();

    std::cout << "请输入密码：";
    std::cin >> pwd;
    clearInputBuffer();

    std::cout << "请输入姓名：";
    std::getline(std::cin, name);

    std::cout << "请输入手机号：";
    std::getline(std::cin, phone);

    std::cout << "请输入收货地址：";
    std::getline(std::cin, addr);

    // 调用系统注册方法
    system->customerRegister(acc, pwd, name, phone, addr);
}

// 主菜单：提供系统功能入口
void showMainMenu() {
    std::cout << "\n================ 网上购物系统 ================" << std::endl;
    std::cout << "1. 管理员登录" << std::endl;
    std::cout << "2. 顾客登录" << std::endl;
    std::cout << "3. 顾客注册" << std::endl;
    std::cout << "4. 退出系统" << std::endl;
    std::cout << "==============================================" << std::endl;
    std::cout << "请选择功能（1-4）：";
}

// 顾客子菜单：登录后提供密码修改、查看信息等功能
void showCustomerSubMenu() {
    std::cout << "\n================ 顾客中心 ================" << std::endl;
    std::cout << "1. 修改密码" << std::endl;
    std::cout << "2. 查看个人信息" << std::endl;
    std::cout << "3. 退出登录" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "请选择功能（1-3）：";
}

int main() {
    // 获取系统唯一实例
    ShoppingSystem* system = ShoppingSystem::getInstance();
    Customer* currentCustomer = nullptr; // 记录当前登录的顾客（初始为未登录）
    int choice = 0;

    do {
        showMainMenu();
        std::cin >> choice;
        clearInputBuffer(); // 清空输入缓冲区，避免后续getline异常

        switch (choice) {
            case 1: { // 管理员登录
                std::string acc, pwd;
                std::cout << "\n=== 管理员登录 ===" << std::endl;
                std::cout << "预设管理员账户：" << system->getPresetAdminAccount() << std::endl;
                std::cout << "请输入管理员账户：";
                std::cin >> acc;
                std::cout << "请输入管理员密码：";
                std::cin >> pwd;
                clearInputBuffer();
                system->adminLogin(acc, pwd);
                // 注：后续上机可扩展管理员后台功能（如商品管理）
                break;
            }

            case 2: { // 顾客登录
                if (currentCustomer != nullptr) {
                    std::cout << "提示：您已登录，无需重复登录！" << std::endl;
                    break;
                }
                std::string acc, pwd;
                std::cout << "\n=== 顾客登录 ===" << std::endl;
                std::cout << "请输入账户名：";
                std::cin >> acc;
                std::cout << "请输入密码：";
                std::cin >> pwd;
                clearInputBuffer();
                currentCustomer = system->customerLogin(acc, pwd);

                // 登录成功后进入顾客子菜单
                if (currentCustomer != nullptr) {
                    int subChoice = 0;
                    do {
                        showCustomerSubMenu();
                        std::cin >> subChoice;
                        clearInputBuffer();

                        switch (subChoice) {
                            case 1: changeCustomerPassword(currentCustomer); break;
                            case 2: currentCustomer->showInfo(); break;
                            case 3: 
                                std::cout << "退出登录成功！" << std::endl;
                                currentCustomer = nullptr; // 重置当前登录顾客
                                break;
                            default: std::cout << "无效选择，请重新输入！" << std::endl;
                        }
                    } while (subChoice != 3);
                }
                break;
            }

            case 3: // 顾客注册
                customerRegisterFlow(system);
                break;

            case 4: // 退出系统
                std::cout << "退出系统成功，感谢使用！" << std::endl;
                break;

            default:
                std::cout << "无效选择，请输入1-4之间的数字！" << std::endl;
        }
    } while (choice != 4);

    // 释放系统实例（避免内存泄漏）
    delete system;
    return 0;
}