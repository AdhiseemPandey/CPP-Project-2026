

#include <iostream>
#include <string>

namespace chess {

class SiteMock {
public:
    SiteMock() : pageTitle("C++ Chess Mock Site") {}

    void renderBoard() const {
        std::cout << "[SiteMock] Rendering mock chess board section...\n";
    }

    void renderControls() const {
        std::cout << "[SiteMock] Rendering mock control buttons...\n";
    }

    void renderStatusPanel() const {
        std::cout << "[SiteMock] Current turn: White\n";
        std::cout << "[SiteMock] Status: Ready to play\n";
    }

    void showStatus() const {
        std::cout << "[SiteMock] Page: " << pageTitle << std::endl;
    }

private:
    std::string pageTitle;
};

} // namespace chess

int main() {
    chess::SiteMock mockSite;
    mockSite.showStatus();
    mockSite.renderBoard();
    mockSite.renderControls();
    mockSite.renderStatusPanel();
    return 0;
}
