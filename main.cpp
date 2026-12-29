#include "ShoppingSystem.h"

// 安全读取整数：非法输入时恢复流并丢弃该行，EOF 时返回 false（避免无限循环）
bool readInt(int& value) {
    if (!(std::cin >> value)) {
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        clearInputBuffer();
        return false;
    }
    clearInputBuffer();
    return true;
}

// 安全读取单个 token（账户名/密码），并清空行尾残留
bool readToken(std::string& value) {
    if (!(std::cin >> value)) {
        return false;
    }
    clearInputBuffer();
    return true;
}

// 顾客密码修改流程：接收用户输入，调用Customer类方法
void changeCustomerPassword(Customer* currCust) {
    if (currCust == nullptr) {
        std::cout << "错误：请先登录！" << std::endl;
        return;
    }

    std::string oldPwd, newPwd, confirmPwd;
    std::cout << "\n=== 修改密码 ===" << std::endl;
    std::cout << "请输入原密码：";
    if (!readToken(oldPwd)) {
        return;
    }

    // 验证原密码
    if (!currCust->checkPassword(oldPwd)) {
        std::cout << "原密码错误，修改失败！" << std::endl;
        return;
    }

    // 输入新密码并确认（避免输入错误）
    std::cout << "请输入新密码：";
    if (!readToken(newPwd)) {
        return;
    }
    std::cout << "请再次确认新密码：";
    if (!readToken(confirmPwd)) {
        return;
    }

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
    if (!readToken(acc)) {
        return;
    }

    std::cout << "请输入密码：";
    if (!readToken(pwd)) {
        return;
    }

    std::cout << "请输入姓名：";
    if (!std::getline(std::cin, name)) {
        return;
    }

    std::cout << "请输入手机号：";
    if (!std::getline(std::cin, phone)) {
        return;
    }

    std::cout << "请输入收货地址：";
    if (!std::getline(std::cin, addr)) {
        return;
    }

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
    // 获取系统唯一实例（Meyers 单例，无需手动 delete）
    ShoppingSystem* system = ShoppingSystem::getInstance();
    Customer* currentCustomer = nullptr; // 记录当前登录的顾客（初始为未登录）
    int choice = 0;

    while (true) {
        showMainMenu();
        if (!readInt(choice)) {
            if (std::cin.eof()) {
                std::cout << "\n输入结束，退出系统。感谢使用！" << std::endl;
                break;
            }
            std::cout << "无效选择，请输入1-4之间的数字！" << std::endl;
            continue;
        }

        switch (choice) {
            case 1: { // 管理员登录
                std::string acc, pwd;
                std::cout << "\n=== 管理员登录 ===" << std::endl;
                std::cout << "预设管理员账户：" << system->getPresetAdminAccount() << std::endl;
                std::cout << "请输入管理员账户：";
                if (!readToken(acc)) {
                    std::cout << "\n输入结束，退出系统。感谢使用！" << std::endl;
                    return 0;
                }
                std::cout << "请输入管理员密码：";
                if (!readToken(pwd)) {
                    std::cout << "\n输入结束，退出系统。感谢使用！" << std::endl;
                    return 0;
                }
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
                if (!readToken(acc)) {
                    std::cout << "\n输入结束，退出系统。感谢使用！" << std::endl;
                    return 0;
                }
                std::cout << "请输入密码：";
                if (!readToken(pwd)) {
                    std::cout << "\n输入结束，退出系统。感谢使用！" << std::endl;
                    return 0;
                }
                currentCustomer = system->customerLogin(acc, pwd);

                // 登录成功后进入顾客子菜单
                if (currentCustomer != nullptr) {
                    int subChoice = 0;
                    while (true) {
                        showCustomerSubMenu();
                        if (!readInt(subChoice)) {
                            if (std::cin.eof()) {
                                currentCustomer = nullptr;
                                break;
                            }
                            std::cout << "无效选择，请重新输入！" << std::endl;
                            continue;
                        }

                        switch (subChoice) {
                            case 1: changeCustomerPassword(currentCustomer); break;
                            case 2: currentCustomer->showInfo(); break;
                            case 3:
                                std::cout << "退出登录成功！" << std::endl;
                                currentCustomer = nullptr; // 重置当前登录顾客
                                break;
                            default: std::cout << "无效选择，请重新输入！" << std::endl;
                        }
                        if (subChoice == 3) {
                            break;
                        }
                    }
                }
                break;
            }

            case 3: // 顾客注册
                customerRegisterFlow(system);
                break;

            case 4: // 退出系统
                std::cout << "退出系统成功，感谢使用！" << std::endl;
                return 0;

            default:
                std::cout << "无效选择，请输入1-4之间的数字！" << std::endl;
        }
    }

    return 0;
}
