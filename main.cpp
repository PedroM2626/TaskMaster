#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <limits>
#include <sstream>
#include <vector>
#include <iomanip>
#include "automation.h"

class ConsoleInterface {
private:
    AutomationEngine automation;
    bool running;

public:
    ConsoleInterface() : running(true) {}

    void run() {
        showWelcome();
        
        while (running) {
            showMainMenu();
            int choice = getChoice();
            handleMenuChoice(choice);
        }
        
        std::cout << "\nDesligando sistema de automação..." << std::endl;
        automation.emergencyStopAll();
    }

private:
    void showWelcome() {
        std::cout << "\n";
        std::cout << "╔══════════════════════════════════════════════════════════╗\n";
        std::cout << "║              SISTEMA DE AUTOMAÇÃO DESKTOP               ║\n";
        std::cout << "║                     C++ Edition                          ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════╝\n";
        std::cout << "\nSistema iniciado em modo de simulação para ambiente Replit\n";
        std::cout << "Pressione CTRL+C a qualquer momento para parada de emergência\n\n";
    }

    void showMainMenu() {
        std::cout << "\n╔═══════════════ MENU PRINCIPAL ═══════════════╗\n";
        std::cout << "║  1. Auto Clicker                             ║\n";
        std::cout << "║  2. Key Smasher                              ║\n";
        std::cout << "║  3. Anti-AFK                                 ║\n";
        std::cout << "║  4. Auto Tasker                              ║\n";
        std::cout << "║  5. Status do Sistema                        ║\n";
        std::cout << "║  6. Posição do Mouse                         ║\n";
        std::cout << "║  7. Parada de Emergência                     ║\n";
        std::cout << "║  0. Sair                                     ║\n";
        std::cout << "╚══════════════════════════════════════════════╝\n";
        std::cout << "Escolha uma opção: ";
    }

    int getChoice() {
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return -1;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return choice;
    }

    void handleMenuChoice(int choice) {
        switch (choice) {
            case 1: handleAutoClicker(); break;
            case 2: handleKeySmasher(); break;
            case 3: handleAntiAFK(); break;
            case 4: handleAutoTasker(); break;
            case 5: showSystemStatus(); break;
            case 6: showMousePosition(); break;
            case 7: emergencyStop(); break;
            case 0: running = false; break;
            default: 
                std::cout << "\n❌ Opção inválida! Tente novamente.\n";
                break;
        }
    }

    void handleAutoClicker() {
        std::cout << "\n╔════════════ AUTO CLICKER ════════════╗\n";
        
        if (automation.isClickerRunning()) {
            std::cout << "║ Status: 🟢 ATIVO                     ║\n";
            std::cout << "║                                      ║\n";
            std::cout << "║ 1. Parar Auto Clicker                ║\n";
            std::cout << "║ 0. Voltar                            ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            std::cout << "Opção: ";
            
            int choice = getChoice();
            if (choice == 1) {
                automation.stopAutoClicker();
                std::cout << "\n✅ Auto Clicker parado!\n";
            }
        } else {
            std::cout << "║ Status: 🔴 INATIVO                   ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            
            ClickConfig config = getClickerConfig();
            if (automation.startAutoClicker(config)) {
                std::cout << "\n✅ Auto Clicker iniciado!\n";
                std::cout << "Posição: (" << config.position.x << ", " << config.position.y << ")\n";
                std::cout << "Botão: " << config.button << "\n";
                std::cout << "Intervalo: " << config.interval << "ms\n";
                std::cout << "Cliques: " << (config.count == 0 ? "Infinito" : std::to_string(config.count)) << "\n";
            } else {
                std::cout << "\n❌ Erro ao iniciar Auto Clicker!\n";
            }
        }
    }

    ClickConfig getClickerConfig() {
        ClickConfig config;
        
        std::cout << "\n📝 Configuração do Auto Clicker:\n";
        
        std::cout << "Posição X (padrão 500): ";
        std::string input;
        std::getline(std::cin, input);
        config.position.x = input.empty() ? 500 : std::stoi(input);
        
        std::cout << "Posição Y (padrão 500): ";
        std::getline(std::cin, input);
        config.position.y = input.empty() ? 500 : std::stoi(input);
        
        std::cout << "Botão (left/right/middle, padrão left): ";
        std::getline(std::cin, input);
        config.button = input.empty() ? "left" : input;
        
        std::cout << "Intervalo em ms (padrão 1000): ";
        std::getline(std::cin, input);
        config.interval = input.empty() ? 1000 : std::stoi(input);
        
        std::cout << "Número de cliques (0 = infinito, padrão 0): ";
        std::getline(std::cin, input);
        config.count = input.empty() ? 0 : std::stoi(input);
        
        return config;
    }

    void handleKeySmasher() {
        std::cout << "\n╔════════════ KEY SMASHER ═════════════╗\n";
        
        if (automation.isKeySmasherRunning()) {
            std::cout << "║ Status: 🟢 ATIVO                     ║\n";
            std::cout << "║                                      ║\n";
            std::cout << "║ 1. Parar Key Smasher                 ║\n";
            std::cout << "║ 0. Voltar                            ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            std::cout << "Opção: ";
            
            int choice = getChoice();
            if (choice == 1) {
                automation.stopKeySmasher();
                std::cout << "\n✅ Key Smasher parado!\n";
            }
        } else {
            std::cout << "║ Status: 🔴 INATIVO                   ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            
            KeySmasherConfig config = getKeySmasherConfig();
            if (automation.startKeySmasher(config)) {
                std::cout << "\n✅ Key Smasher iniciado!\n";
                std::cout << "Sequência: " << config.sequence << "\n";
                std::cout << "Intervalo: " << config.interval << "ms\n";
                std::cout << "Repetições: " << (config.repeat == 0 ? "Infinito" : std::to_string(config.repeat)) << "\n";
                std::cout << "Aleatório: " << (config.randomize ? "Sim" : "Não") << "\n";
            } else {
                std::cout << "\n❌ Erro ao iniciar Key Smasher!\n";
            }
        }
    }

    KeySmasherConfig getKeySmasherConfig() {
        KeySmasherConfig config;
        std::string input;
        
        std::cout << "\n📝 Configuração do Key Smasher:\n";
        
        std::cout << "Sequência de teclas (padrão 'space'): ";
        std::getline(std::cin, input);
        config.sequence = input.empty() ? "space" : input;
        
        std::cout << "Intervalo em ms (padrão 100): ";
        std::getline(std::cin, input);
        config.interval = input.empty() ? 100 : std::stoi(input);
        
        std::cout << "Repetições (0 = infinito, padrão 0): ";
        std::getline(std::cin, input);
        config.repeat = input.empty() ? 0 : std::stoi(input);
        
        std::cout << "Ordem aleatória? (s/n, padrão n): ";
        std::getline(std::cin, input);
        config.randomize = (input == "s" || input == "S");
        
        return config;
    }

    void handleAntiAFK() {
        std::cout << "\n╔═════════════ ANTI-AFK ═══════════════╗\n";
        
        if (automation.isAntiAFKRunning()) {
            std::cout << "║ Status: 🟢 ATIVO                     ║\n";
            std::cout << "║                                      ║\n";
            std::cout << "║ 1. Parar Anti-AFK                    ║\n";
            std::cout << "║ 0. Voltar                            ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            std::cout << "Opção: ";
            
            int choice = getChoice();
            if (choice == 1) {
                automation.stopAntiAFK();
                std::cout << "\n✅ Anti-AFK parado!\n";
            }
        } else {
            std::cout << "║ Status: 🔴 INATIVO                   ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            
            AntiAFKConfig config = getAntiAFKConfig();
            if (automation.startAntiAFK(config)) {
                std::cout << "\n✅ Anti-AFK iniciado!\n";
                std::cout << "Ação: " << config.action << "\n";
                std::cout << "Intervalo: " << config.interval << " segundos\n";
                std::cout << "Alcance: " << config.range << " pixels\n";
                std::cout << "Modo sutil: " << (config.subtle ? "Sim" : "Não") << "\n";
            } else {
                std::cout << "\n❌ Erro ao iniciar Anti-AFK!\n";
            }
        }
    }

    AntiAFKConfig getAntiAFKConfig() {
        AntiAFKConfig config;
        std::string input;
        
        std::cout << "\n📝 Configuração do Anti-AFK:\n";
        
        std::cout << "Ação (mouse_move/key_press/mouse_click/scroll, padrão mouse_move): ";
        std::getline(std::cin, input);
        config.action = input.empty() ? "mouse_move" : input;
        
        std::cout << "Intervalo em segundos (padrão 30): ";
        std::getline(std::cin, input);
        config.interval = input.empty() ? 30 : std::stoi(input);
        
        std::cout << "Alcance de movimento em pixels (padrão 5): ";
        std::getline(std::cin, input);
        config.range = input.empty() ? 5 : std::stoi(input);
        
        std::cout << "Modo sutil? (s/n, padrão s): ";
        std::getline(std::cin, input);
        config.subtle = (input.empty() || input == "s" || input == "S");
        
        return config;
    }

    void handleAutoTasker() {
        std::cout << "\n╔════════════ AUTO TASKER ═════════════╗\n";
        
        if (automation.isTaskerRunning()) {
            std::cout << "║ Status: 🟢 ATIVO                     ║\n";
            std::cout << "║                                      ║\n";
            std::cout << "║ 1. Parar Auto Tasker                 ║\n";
            std::cout << "║ 0. Voltar                            ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            std::cout << "Opção: ";
            
            int choice = getChoice();
            if (choice == 1) {
                automation.stopAutoTasker();
                std::cout << "\n✅ Auto Tasker parado!\n";
            }
        } else {
            std::cout << "║ Status: 🔴 INATIVO                   ║\n";
            std::cout << "╚══════════════════════════════════════╝\n";
            
            TaskerConfig config = getTaskerConfig();
            if (automation.startAutoTasker(config)) {
                std::cout << "\n✅ Auto Tasker iniciado!\n";
                std::cout << "Tarefas: " << config.sequence.size() << "\n";
                std::cout << "Repetições: " << (config.repeat == 0 ? "Infinito" : std::to_string(config.repeat)) << "\n";
                std::cout << "Atraso entre repetições: " << config.delay << "ms\n";
            } else {
                std::cout << "\n❌ Erro ao iniciar Auto Tasker!\n";
            }
        }
    }

    TaskerConfig getTaskerConfig() {
        TaskerConfig config;
        std::string input;
        
        std::cout << "\n📝 Configuração do Auto Tasker:\n";
        std::cout << "Criando sequência simples de exemplo...\n";
        
        // Criar uma sequência simples de exemplo
        TaskAction action1;
        action1.type = "click";
        action1.position = Point(400, 300);
        action1.button = "left";
        action1.delay = 500;
        
        TaskAction action2;
        action2.type = "key";
        action2.key = "space";
        action2.delay = 500;
        
        TaskAction action3;
        action3.type = "wait";
        action3.duration = 1000;
        action3.delay = 0;
        
        config.sequence = {action1, action2, action3};
        
        std::cout << "Repetições (0 = infinito, padrão 1): ";
        std::getline(std::cin, input);
        config.repeat = input.empty() ? 1 : std::stoi(input);
        
        std::cout << "Atraso entre repetições em ms (padrão 1000): ";
        std::getline(std::cin, input);
        config.delay = input.empty() ? 1000 : std::stoi(input);
        
        return config;
    }

    void showSystemStatus() {
        std::cout << "\n╔═══════════ STATUS DO SISTEMA ═══════════╗\n";
        std::cout << "║                                         ║\n";
        std::cout << "║ Auto Clicker:  " << (automation.isClickerRunning() ? "🟢 ATIVO    " : "🔴 INATIVO  ") << "    ║\n";
        std::cout << "║ Key Smasher:   " << (automation.isKeySmasherRunning() ? "🟢 ATIVO    " : "🔴 INATIVO  ") << "    ║\n";
        std::cout << "║ Anti-AFK:      " << (automation.isAntiAFKRunning() ? "🟢 ATIVO    " : "🔴 INATIVO  ") << "    ║\n";
        std::cout << "║ Auto Tasker:   " << (automation.isTaskerRunning() ? "🟢 ATIVO    " : "🔴 INATIVO  ") << "    ║\n";
        std::cout << "║                                         ║\n";
        std::cout << "║ Modo: Simulação (Replit)               ║\n";
        std::cout << "╚═════════════════════════════════════════╝\n";
        
        std::cout << "\nPressione Enter para continuar...";
        std::cin.get();
    }

    void showMousePosition() {
        Point pos = automation.getCurrentMousePosition();
        std::cout << "\n╔═══════════ POSIÇÃO DO MOUSE ════════════╗\n";
        std::cout << "║                                         ║\n";
        std::cout << "║ X: " << std::setw(4) << pos.x << "                              ║\n";
        std::cout << "║ Y: " << std::setw(4) << pos.y << "                              ║\n";
        std::cout << "║                                         ║\n";
        std::cout << "║ (Posição simulada em ambiente Replit)  ║\n";
        std::cout << "╚═════════════════════════════════════════╝\n";
        
        std::cout << "\nPressione Enter para continuar...";
        std::cin.get();
    }

    void emergencyStop() {
        std::cout << "\n🚨 EXECUTANDO PARADA DE EMERGÊNCIA...\n";
        automation.emergencyStopAll();
        std::cout << "✅ Todos os processos de automação foram interrompidos!\n";
        
        std::cout << "\nPressione Enter para continuar...";
        std::cin.get();
    }
};

int main() {
    try {
        ConsoleInterface interface;
        interface.run();
    } catch (const std::exception& e) {
        std::cerr << "Erro fatal: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}