
#include <atomic>
#include <csignal>
#include <iostream>
#include <string>
#include <string_view>

namespace {

constexpr std::string_view kAppName = "Xnull";
constexpr std::string_view kVersion = "0.1.0";

std::atomic<bool> g_running{true};

void handle_signal(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        g_running.store(false);
    }
}

void print_help() {
    std::cout << "Uso: xnull [opciones]\n\n"
              << "Opciones:\n"
              << "  -h, --help     Muestra esta ayuda\n"
              << "  -v, --version  Muestra la version del programa\n";
}

void print_version() {
    std::cout << kAppName << " v" << kVersion << '\n';
}

int run_app() {
    std::cout << "Iniciando " << kAppName << "...\n";

    // Logica principal del programa aqui.
    // Usa g_running.load() si tienes un bucle de ejecucion continuo.

    std::cout << kAppName << " finalizado correctamente.\n";
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    std::signal(SIGINT, handle_signal);
    std::signal(SIGTERM, handle_signal);

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg{argv[i]};
        if (arg == "-h" || arg == "--help") {
            print_help();
            return 0;
        }
        if (arg == "-v" || arg == "--version") {
            print_version();
            return 0;
        }
        std::cerr << "Opcion desconocida: " << arg << "\n"
                  << "Usa 'xnull --help' para ver las opciones disponibles.\n";
        return 1;
    }

    try {
        return run_app();
    } catch (const std::exception& ex) {
        std::cerr << "Error fatal en " << kAppName << ": " << ex.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Error fatal desconocido en " << kAppName << ".\n";
        return 1;
    }
}