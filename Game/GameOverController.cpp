#include "GameOverController.h"
#include "ChaosRumble.h"

GameOverController::GameOverController(GameObject* gameObject) : GUIComponent(gameObject) {
}

GameOverController::~GameOverController() {}

// Function to handle button click
void GameOverController::onRestartButtonClicked() {
    Engine::GetInstance()->sceneManager->transitionToScene("MainScene");

    ChaosRumble::GetInstance()->score = 0;
}

void GameOverController::onQuitButtonClicked()
{
    Engine::GetInstance()->renderer.stopEventLoop();
}

void GameOverController::onGui() {
    // Get the window size
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 windowSize = io.DisplaySize;

    renderHeadline(windowSize);
    renderScore(windowSize);
    renderRestartButton(windowSize);
    renderQuitButton(windowSize);
}

void GameOverController::renderHeadline(ImVec2& windowSize)
{

    // Begin a new ImGui window
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::SetWindowSize(windowSize); // Set the window size to match the screen
    ImGui::SetWindowPos(ImVec2(0, 0)); // Position it at the top-left corner

    // Headline
    ImGui::PushFont(Engine::GetInstance()->headlineFont);
    const char* headline = "GAME OVER";
    ImVec2 textSize = ImGui::CalcTextSize(headline);
    ImGui::SetCursorPosX((windowSize.x - textSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(50); // Set vertical position at 50px from the top
    ImGui::Text("%s", headline);
    ImGui::PopFont();
    ImGui::End();
}

void GameOverController::renderScore(ImVec2& windowSize)
{
    // Score
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::PushFont(Engine::GetInstance()->buttonFont);
    int score = ChaosRumble::GetInstance()->score;  // Get the current score
    std::string scoreText = "Your Score: " + std::to_string(score); // Create the full text

    // Calculate the text size
    ImVec2 scoreTextSize = ImGui::CalcTextSize(scoreText.c_str());
    ImGui::SetCursorPosX((windowSize.x - scoreTextSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(200); // Set vertical position at 50px from the top
    ImGui::Text("%s", scoreText.c_str());
    ImGui::PopFont();
    ImGui::End();
}

void GameOverController::renderRestartButton(ImVec2& windowSize)
{
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::PushFont(Engine::GetInstance()->buttonFont);

    float buttonYPosition = 400.0f;
    ImVec2 buttonSize(300, 100);

    // Push transparent styles for the button
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));       // Transparent background
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Transparent when hovered
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Transparent when clicked

    // Set button position
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(buttonYPosition);

    // Button interaction logic
    if (ImGui::Button("Restart", buttonSize)) { // Hidden button label
        onRestartButtonClicked();
    }

    // Manage hover/active text color
    ImVec4 normalColor = ImGui::GetStyleColorVec4(ImGuiCol_Text);
    ImVec4 hoverColor = ImVec4(0.5f, 0.0f, 0.0f, 1.0f);  // Dark red
    ImVec4 activeColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // Bright red
    ImVec4 currentColor = normalColor;

    // Determine button state
    if (ImGui::IsItemHovered()) {
        currentColor = hoverColor;
    }
    if (ImGui::IsItemActive()) {
        currentColor = activeColor;
    }

    // Set text color
    ImGui::PushStyleColor(ImGuiCol_Text, currentColor);

    // Draw the button label (text)
    ImVec2 restartTextSize = ImGui::CalcTextSize("Restart");
    ImGui::SetCursorPosX((windowSize.x - restartTextSize.x) * 0.5f);
    ImGui::SetCursorPosY(buttonYPosition + (buttonSize.y - restartTextSize.y) * 0.5f);
    ImGui::Text("Restart");

    // Restore style colors
    ImGui::PopStyleColor(4);

    ImGui::PopFont();
    ImGui::End();
}

void GameOverController::renderQuitButton(ImVec2& windowSize)
{
    ImGui::Begin("Chaos Rumble", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::PushFont(Engine::GetInstance()->buttonFont);

    float buttonYPosition = 500.0f;
    ImVec2 buttonSize(200, 100);

    // Push transparent styles for the button
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));       // Transparent background
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Transparent when hovered
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Transparent when clicked

    // Set button position
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) * 0.5f); // Center horizontally
    ImGui::SetCursorPosY(buttonYPosition);

    // Button interaction logic
    if (ImGui::Button("Quit", buttonSize)) { // Hidden button label
        onQuitButtonClicked();
    }

    // Manage hover/active text color
    ImVec4 normalColor = ImGui::GetStyleColorVec4(ImGuiCol_Text);
    ImVec4 hoverColor = ImVec4(0.5f, 0.0f, 0.0f, 1.0f);  // Dark red
    ImVec4 activeColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // Bright red
    ImVec4 currentColor = normalColor;

    // Determine button state
    if (ImGui::IsItemHovered()) {
        currentColor = hoverColor;
    }
    if (ImGui::IsItemActive()) {
        currentColor = activeColor;
    }

    // Set text color
    ImGui::PushStyleColor(ImGuiCol_Text, currentColor);

    // Draw the button label (text)
    ImVec2 restartTextSize = ImGui::CalcTextSize("Quit");
    ImGui::SetCursorPosX((windowSize.x - restartTextSize.x) * 0.5f);
    ImGui::SetCursorPosY(buttonYPosition + (buttonSize.y - restartTextSize.y) * 0.5f);
    ImGui::Text("Quit");

    // Restore style colors
    ImGui::PopStyleColor(4);

    ImGui::PopFont();
    ImGui::End();
}