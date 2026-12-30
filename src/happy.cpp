#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <random>

// ===== Màu terminal (ANSI escape codes) =====
namespace Color {
    const std::string Reset  = "\033[0m";
    const std::string Bold   = "\033[1m";
    const std::string Red    = "\033[31m";
    const std::string Green  = "\033[32m";
    const std::string Yellow = "\033[33m";
    const std::string Blue   = "\033[34m";
    const std::string Magenta= "\033[35m";
    const std::string Cyan   = "\033[36m";
    const std::string White  = "\033[37m";
    const std::vector<std::string> All = {
        Red, Green, Yellow, Blue, Magenta, Cyan, White
    };
}

void sleep_ms(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// In từng ký tự với hiệu ứng gõ chữ
void typewriter(const std::string& text, const std::string& color, int delay_ms = 30) {
    std::cout << color << Color::Bold;
    for (char c : text) {
        std::cout << c << std::flush;
        sleep_ms(delay_ms);
    }
    std::cout << Color::Reset << '\n';
}

// Vẽ pháo hoa ngẫu nhiên
void firework(int width = 40, int height = 12) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> xDist(0, width - 1);
    std::uniform_int_distribution<int> yDist(0, height - 1);
    std::uniform_int_distribution<int> colorDist(0, Color::All.size() - 1);
    std::uniform_int_distribution<int> sparkDist(15, 35);

    int cx = xDist(rng);
    int cy = yDist(rng);
    int sparks = sparkDist(rng);

    std::vector<std::string> grid(height, std::string(width, ' '));
    std::vector<std::vector<std::string>> gridColor(height, std::vector<std::string>(width, ""));

    const char* symbols[] = {".", "*", "+", "o", "°"};
    std::uniform_int_distribution<int> symDist(0, 4);

    for (int i = 0; i < sparks; ++i) {
        int dx = static_cast<int>(rng() % 7) - 3;
        int dy = static_cast<int>(rng() % 5) - 2;
        int px = cx + dx;
        int py = cy + dy;
        if (px >= 0 && px < width && py >= 0 && py < height) {
            grid[py][px] = symbols[symDist(rng)][0];
            gridColor[py][px] = Color::All[colorDist(rng)];
        }
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (!gridColor[y][x].empty())
                std::cout << gridColor[y][x] << Color::Bold << grid[y][x] << Color::Reset;
            else
                std::cout << ' ';
        }
        std::cout << '\n';
    }
}

// ASCII art chữ "2027"
void banner() {
    const std::string art =
R"(
  ██████╗  ██████╗ ██████╗ ███████╗
  ╚════██╗██╔═████╗╚════██╗╚════██║
   █████╔╝██║██╔██║ █████╔╝   ██╔╝
  ██╔═══╝ ████╔╝██║ ╚═══██╗  ██╔╝
  ███████╗╚██████╔╝██████╔╝  ██║
  ╚══════╝ ╚═════╝ ╚═════╝   ╚═╝
)";
    std::cout << Color::Cyan << Color::Bold << art << Color::Reset << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);

    // 1) Khai mạc
    std::cout << '\n';
    typewriter("  ✨  HAPPY NEW YEAR 2027  ✨", Color::Yellow, 40);
    sleep_ms(400);

    // 2) Banner ASCII
    banner();
    sleep_ms(500);

    // 3) Pháo hoa (3 đợt)
    std::cout << Color::Magenta << Color::Bold
              << "\n  🎆  PHÁO HOA ĐÊM GIAO THỪA  🎆\n"
              << Color::Reset;
    for (int i = 0; i < 3; ++i) {
        firework();
        sleep_ms(700);
    }

    // 4) Lời chúc
    std::cout << '\n';
    typewriter("  Chúc bạn một năm mới an khang thịnh vượng!", Color::Green, 25);
    typewriter("  Chúc gia đình luôn mạnh khỏe, hạnh phúc!", Color::Green, 25);
    typewriter("  Chúc mọi dự định đều thành hiện thực!", Color::Green, 25);
    typewriter("  Và code thì luôn... compile không lỗi! 🚀", Color::Cyan, 25);

    sleep_ms(500);
    std::cout << '\n';
    typewriter("  — Chúc mừng năm mới 2027 —", Color::Yellow, 40);
    std::cout << '\n';

    return 0;
}
