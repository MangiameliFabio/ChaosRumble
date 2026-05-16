#include "MainMenuController.h"
#include "ChaosRumble.h"

MainMenuController::MainMenuController(GameObject* gameObject) : GUIComponent(gameObject) {
}

MainMenuController::~MainMenuController() {}

void MainMenuController::onStartButtonClicked() {
    Engine::GetInstance()->sceneManager->transitionToScene("MainScene");

    ChaosRumble::GetInstance()->InitGame();
}

void MainMenuController::onQuitButtonClicked() {
    Engine::GetInstance()->renderer.stopEventLoop();
}

void MainMenuController::onGui() {
    // Get the window size
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 windowSize = io.DisplaySize;

    renderHeadline(windowSize);
    renderStartButton(windowSize);
    renderQuitButton(windowSize);
    
}
void MainMenuController::renderHeadline(ImVec2& windowSize)
{
    // Begin a new ImGui window
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::SetWindowSize(windowSize); // Set the window size to match the screen
    ImGui::SetWindowPos(ImVec2(0, 0)); // Position it at the top-left corner

    // Headline
    ImGui::PushFont(Engine::GetInstance()->headlineFont);
    const char* headline = "ChaosRumble";
    ImVec2 textSize = ImGui::CalcTextSize(headline);
    ImGui::SetCursorPosX((windowSize.x - textSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(50); // Set vertical position at 50px from the top
    ImGui::Text("%s", headline);
    ImGui::PopFont();
    ImGui::End();
}
void MainMenuController::renderStartButton(ImVec2& windowSize)
{
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::PushFont(Engine::GetInstance()->buttonFont);
    float buttonYPosition = 300.0f;
    ImVec2 buttonSize(200, 100);

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));       // Transparent background
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Transparent when hovered
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Transparent when clicked

    // Set button position
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(buttonYPosition);

    // Draw the button and check for clicks
    if (ImGui::Button("Start", buttonSize)) {
        onStartButtonClicked();
    }

    // Change text color based on hover and click states
    ImVec4 normalColor = ImGui::GetStyleColorVec4(ImGuiCol_Text);
    ImVec4 hoverColor = ImVec4(0.5f, 0.0f, 0.0f, 1.0f);  // Dark red
    ImVec4 activeColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // Bright red
    ImVec4 currentColor = normalColor;

    // Check hover state of the button itself (AFTER the button is drawn)
    if (ImGui::IsItemHovered()) {
        currentColor = hoverColor;
    }
    if (ImGui::IsItemActive()) {
        currentColor = activeColor;
    }

    // Apply text color only when the button is hovered or active
    ImGui::PushStyleColor(ImGuiCol_Text, currentColor);

    // Draw the button text
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) * 0.5f + (buttonSize.x * 0.5f) - (ImGui::CalcTextSize("Start").x * 0.5f));
    ImGui::SetCursorPosY(buttonYPosition + (buttonSize.y * 0.5f) - (ImGui::CalcTextSize("Start").y * 0.5f));
    ImGui::Text("Start");

    // Restore styles
    ImGui::PopStyleColor(4);

    ImGui::PopFont();
    ImGui::End();
}
void MainMenuController::renderQuitButton(ImVec2& windowSize)
{
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::PushFont(Engine::GetInstance()->buttonFont);
    float buttonYPosition = 400.0f;
    ImVec2 buttonSize(200, 100);

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));       // Transparent background
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Transparent when hovered
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Transparent when clicked

    // Set button position
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(buttonYPosition);

    // Draw the button and check for clicks
    if (ImGui::Button("Quit", buttonSize)) {
        onQuitButtonClicked();
    }

    // Change text color based on hover and click states
    ImVec4 normalColor = ImGui::GetStyleColorVec4(ImGuiCol_Text);
    ImVec4 hoverColor = ImVec4(0.5f, 0.0f, 0.0f, 1.0f);  // Dark red
    ImVec4 activeColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // Bright red
    ImVec4 currentColor = normalColor;

    // Check hover state of the button itself (AFTER the button is drawn)
    if (ImGui::IsItemHovered()) {
        currentColor = hoverColor;
    }
    if (ImGui::IsItemActive()) {
        currentColor = activeColor;
    }

    // Apply text color only when the button is hovered or active
    ImGui::PushStyleColor(ImGuiCol_Text, currentColor);

    // Draw the button text
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) * 0.5f + (buttonSize.x * 0.5f) - (ImGui::CalcTextSize("Quit").x * 0.5f));
    ImGui::SetCursorPosY(buttonYPosition + (buttonSize.y * 0.5f) - (ImGui::CalcTextSize("Quit").y * 0.5f));
    ImGui::Text("Quit");

    // Restore styles
    ImGui::PopStyleColor(4);

    ImGui::PopFont();
    ImGui::End();
}