#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <exception>
#include "Message.h"

struct UserLoginException : public std::exception {
    const char* what() const noexcept override { return "Пользователь с таким логином уже существует."; }
};

struct UserNameException : public std::exception {
    const char* what() const noexcept override { return "Пользователь не может иметь имя \"всем\""; }
};

struct ChangePasswordException : public std::exception {
    const char* what() const noexcept override { return "Пароли не совпадают"; }
};

class Chat {
private:
    bool _chatRunning = false;
    std::unordered_map<std::string, std::shared_ptr<User>> _users;
    std::vector<std::shared_ptr<Message>> _messages;
    std::shared_ptr<User> _currentUser = nullptr;

    void login();
    void signUp();
    void showChat() const;
    void showAllUsersName() const;
    void sendMessage();

    std::unordered_map<std::string, std::shared_ptr<User>>& getAllUsers() { return _users; }
    std::vector<std::shared_ptr<Message>>& getAllMessages() { return _messages; }

    std::shared_ptr<User> getUserByLogin(const std::string& login) const;
    std::shared_ptr<User> getUserByName(const std::string& name) const;

public:
    void start();
    bool isChatRunning() const { return _chatRunning; }
    std::shared_ptr<User> getCurrentUser() const { return _currentUser; }
    void showLoginMenu();
    void showUserMenu();
    void showChangePasswordMenu();
};
