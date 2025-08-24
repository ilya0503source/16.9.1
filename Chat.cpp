#include "Chat.h"
#include <iostream>
#include <algorithm>
#include <limits>

void Chat::start() {
    _chatRunning = true;
}

std::shared_ptr<User> Chat::getUserByLogin(const std::string& login) const {
    auto it = _users.find(login);
    if (it != _users.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<User> Chat::getUserByName(const std::string& name) const {
    for (const auto& user : _users) {
        if (user.second->getName() == name) {
            return user.second;
        }
    }
    return nullptr;
}

void Chat::signUp() {
    std::string login, password, name;

    std::cout << std::endl << "Регистрация пользователя" << std::endl << std::endl;
    std::cout << "Введите логин: ";
    std::cin >> login;
    std::cout << "Введите пароль: ";
    std::cin >> password;
    std::cout << "Введите имя: ";
    std::cin >> name;

    if (getUserByLogin(login)) {
        throw UserLoginException();
    }

    if (name == "всем") {
        throw UserNameException();
    }

    auto newUser = std::make_shared<User>(login, password, name);
    _users[login] = newUser;
    _currentUser = newUser;
}

void Chat::login() {
    std::string login, password;
    char operation;

    do {
        std::cout << "Введите логин: ";
        std::cin >> login;
        std::cout << "Введите пароль: ";
        std::cin >> password;

        _currentUser = getUserByLogin(login);

        if (_currentUser == nullptr || (password != _currentUser->getPassword())) {
            _currentUser = nullptr;
            std::cout << "Неправильный логин или пароль..." << std::endl;
            std::cout << "Нажмите \"0\" для выхода или любую клавишу для повторной авторизации " << std::endl;
            std::cin >> operation;

            if (operation == '0')
                break;
        }
    } while (!_currentUser);
}

void Chat::sendMessage() {
    std::string to, text;
    showAllUsersName();

    std::cout << "Кому (Введите имя получателя для отправки личного сообщения или \"всем\" - для массовой рассылки): ";
    std::cin >> to;
    std::cout << "Текст сообщения: ";

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, text);

    std::shared_ptr<User> recipient = nullptr;

    if (!(to == "всем" || (recipient = getUserByName(to)))) {
        std::cout << "Пользователя с именем " << to << " не существует" << std::endl;
        return;
    }

    if (to == "всем") {
        _messages.push_back(std::make_shared<Message>(_currentUser->getName(), "Всех", text));
    }
    else {
        _messages.push_back(std::make_shared<Message>(_currentUser->getName(), recipient->getName(), text));
    }
}

void Chat::showAllUsersName() const {
    std::cout << "Все пользователи чата:" << std::endl;
    for (const auto& user : _users) {
        if (_currentUser->getLogin() == user.second->getLogin())
            std::cout << user.second->getName() << " (Вы)" << std::endl;
        else
            std::cout << user.second->getName() << std::endl;
    }
}

void Chat::showChat() const {
    std::string from;
    std::string to;
    std::cout << "Все сообщения:" << std::endl;

    for (const auto& chatMessage : _messages) {
        if (_currentUser->getName() == chatMessage->getFrom())
            from = "Вас";
        else
            from = chatMessage->getFrom();

        if (_currentUser->getName() == chatMessage->getTo())
            to = "Вас";
        else if (chatMessage->getTo() == "Всех")
            to = chatMessage->getTo();
        else
            to = chatMessage->getTo();

        if ((_currentUser->getName() != chatMessage->getFrom()) &&
            (_currentUser->getName() != chatMessage->getTo()) &&
            (to != "Всех"))
            continue;

        std::cout << "Сообщение от: " << from << " Для: " << to << std::endl;
        std::cout << "Текст сообщения: " << chatMessage->getText() << std::endl << std::endl;
    }
}

void Chat::showChangePasswordMenu() {
    std::string password1, password2, password3;
    std::cout << "\"Меню изменения пароля\"" << std::endl << std::endl;
    std::cout << "Введите старый пароль: ";
    std::cin >> password1;

    if (_currentUser->getPassword() != password1) {
        throw ChangePasswordException();
    }

    std::cout << "Введите новый пароль: ";
    std::cin >> password2;
    std::cout << "Повторите новый пароль: ";
    std::cin >> password3;

    if (password2 != password3) {
        throw ChangePasswordException();
    }

    
    for (auto& user : _users) {
        if (user.second->getLogin() == _currentUser->getLogin()) {
            user.second->setPassword(password3);           
            _currentUser = user.second;
            break;
        }
    }

    std::cout << "Пароль успешно изменён!" << std::endl;
}

void Chat::showLoginMenu() {
    _currentUser = nullptr;
    char operation;

    do {
        std::cout << std::endl << "Главное меню" << std::endl
            << "Выберите один из пунктов главного меню:" << std::endl << std::endl
            << "1 - Зарегистрироваться; 2 - Войти; 0 - Закрыть чат" << std::endl;
        std::cin >> operation;

        switch (operation) {
        case '1':
            try {
                signUp();
            }
            catch (const std::exception& e) {
                std::cout << e.what() << std::endl;
            }
            break;
        case '2':
            login();
            break;
        case '0':
            _chatRunning = false;
            break;
        default:
            std::cout << "Выберите один из пунктов главного меню!" << std::endl;
            break;
        }
    } while (!_currentUser && _chatRunning);
}

void Chat::showUserMenu() {
    char operation;
    std::cout << std::endl << "Вы вошли как \"" << _currentUser->getLogin() << "\"" << std::endl;

    while (_currentUser) {
        std::cout << std::endl << "\"Меню пользователя\"" << std::endl
            << "Выберите один из пунктов меню пользователя:" << std::endl << std::endl
            << "1 - Показать сообщения; 2 - Отправить сообщение; 3 - Изменить пароль; 0 - Выйти из аккаунта" << std::endl;
        std::cin >> operation;

        switch (operation) {
        case '1':
            showChat();
            break;
        case '2':
            sendMessage();
            break;
        case '3':
            try {
                showChangePasswordMenu();
            }
            catch (const std::exception& e) {
                std::cout << e.what() << std::endl << std::endl;
            }
            break;
        case '0':
            _currentUser = nullptr;
            break;
        default:
            std::cout << "Выберите один из пунктов меню пользователя!" << std::endl;
            break;
        }
    }
}