#define NOMINMAX
#include "Chat.h"
#include <locale>

int main() {
    std::setlocale(LC_ALL, "");

    Chat chat;
    chat.start();

    while (chat.isChatRunning()) {
        chat.showLoginMenu();
        while (chat.getCurrentUser()) {
            chat.showUserMenu();
        }
    }

    return 0;
}