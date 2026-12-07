//#ifdef isButtonHovered
//#undef isButtonHovered
//#endif
//
//#ifdef clicked
//#undef clicked
//#endif
//
//#ifdef hovered
//#undef hovered
//#endif
#include <algorithm>
#include "GuiButton.hpp"

#include <imgui.h>
#include <cstdio>
#include <utility>
#include <Windows.h>

namespace
{
    //0xRRGGBBAA 形式の色を ImGui 用の色に変換する
    ImU32 ToImU32(unsigned int rgba)
    {
        const unsigned char r =
            static_cast<unsigned char>((rgba >> 24) & 0xFF);
        const unsigned char g =
            static_cast<unsigned char>((rgba >> 16) & 0xFF);
        const unsigned char b =
            static_cast<unsigned char>((rgba >> 8) & 0xFF);
        const unsigned char a =
            static_cast<unsigned char>(rgba & 0xFF);

        return IM_COL32(r, g, b, a);
    }

    ImVec2 ToImVec2(int x, int y)
    {
        return ImVec2(
            static_cast<float>(x),
            static_cast<float>(y)
        );
    }
}

GuiButton::GuiButton(
    int x,
    int y,
    int width,
    int height,
    std::string text
)
    : x(x),
    y(y),
    width(width),
    height(height),
    label(std::move(text))
{
}

void GuiButton::Update()
{
    if (!active_ || width <= 0 || height <= 0)
    {
        hovered_ = false;
        return;
    }

    if (ImGui::GetCurrentContext() == nullptr)
    {
        hovered_ = false;
        return;
    }

    ImGuiViewport* viewport = ImGui::GetMainViewport();
    const ImVec2 buttonMin(viewport->Pos.x + x, viewport->Pos.y + y);
    const ImVec2 buttonMax(buttonMin.x + width, buttonMin.y + height);
    hovered_ = ImGui::IsMouseHoveringRect(buttonMin, buttonMax);

    if (hovered_ && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && onClick)
        onClick();
}

void GuiButton::Draw()
{
    if (!active_ || width <= 0 || height <= 0)
        return;

    if (ImGui::GetCurrentContext() == nullptr)
        return;

    char windowName[64];
    std::snprintf(
        windowName,
        sizeof(windowName),
        "##GuiButton_%p",
        static_cast<void*>(this)
    );

    ImGuiViewport* viewport = ImGui::GetMainViewport();

    ImGui::SetNextWindowViewport(viewport->ID);
    ImGui::SetNextWindowPos(
        ImVec2(viewport->Pos.x + x, viewport->Pos.y + y),
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        ToImVec2(width, height),
        ImGuiCond_Always
    );

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoCollapse;
        //ImGuiWindowFlags_NoDocking; 

    if (!ImGui::Begin(windowName, nullptr, flags))
    {
        ImGui::End();
        return;
    }

    ImGui::SetCursorPos(ImVec2(0.0f, 0.0f));

    const ImVec2 buttonSize(
        static_cast<float>(width),
        static_cast<float>(height)
    );

    const ImVec2 buttonMin = ImGui::GetCursorScreenPos();

    const ImVec2 buttonMax(
        buttonMin.x + buttonSize.x,
        buttonMin.y + buttonSize.y
    );


    ImDrawList* drawList = ImGui::GetWindowDrawList();

    //背景色
    unsigned int backgroundColor = normalColor_;

    if (hovered_)
        backgroundColor = hoveredColor_;

    if (hovered_ &&
        ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        backgroundColor = activeColor_;
    }

    //ボタン背景を描画
    drawList->AddRectFilled(
        buttonMin,
        buttonMax,
        ToImU32(backgroundColor)
    );

    //画像を描画
    if (textureId_ != nullptr)
    {
        drawList->AddImage(
            ImTextureRef(static_cast<ImTextureID>(
            reinterpret_cast<std::uintptr_t>(textureId_))),
            buttonMin,
            buttonMax,
            ImVec2(0.0f, 0.0f),
            ImVec2(1.0f, 1.0f),
            ToImU32(imageTint_)
        );
    }

    //テキストを描画
    if (!label.empty())
    {
        const ImVec2 textSize = ImGui::CalcTextSize(
            label.c_str()
        );

        const ImVec2 textPos(
            buttonMin.x + (buttonSize.x - textSize.x) * 0.5f,
            buttonMin.y + (buttonSize.y - textSize.y) * 0.5f
        );

        drawList->AddText(
            textPos,
            ToImU32(textColor_),
            label.c_str()
        );
    }

    //説明を表示
    if (hovered_ && !description_.empty())
    {
        ImGui::SetTooltip(
            "%s",
            description_.c_str()
        );
    }

    //ボタンの入力領域
    ImGui::SetCursorPos(ImVec2(0.0f, 0.0f));

    ImGui::InvisibleButton(
        "##ButtonHitArea",
        buttonSize
    );

    //フォーカス枠
    if (focused_)
    {
        drawList->AddRect(
            buttonMin,
            buttonMax,
            IM_COL32(255, 255, 0, 255),
            0.0f,
            0,
            2.0f
        );
    }

    ImGui::End();

}

void GuiButton::SetPosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

void GuiButton::SetSize(int newWidth, int newHeight)
{
    width = (std::max)(0, newWidth);
    height = (std::max)(0, newHeight);
}

void GuiButton::SetText(std::string text)
{
    label = std::move(text);
}

void GuiButton::SetFocus(bool focused)
{
    focused_ = focused;
}

bool GuiButton::IsFocused() const
{
    return focused_;
}

void GuiButton::SetActive(bool active)
{
    active_ = active;
}

bool GuiButton::IsActive() const
{
    return active_;
}

void GuiButton::SetDescription(std::string description)
{
    description_ = std::move(description);
}

const std::string& GuiButton::GetDescription() const
{
    return description_;
}

void GuiButton::SetImage(void* textureId)
{
    textureId_ = textureId;
}

void GuiButton::SetImageTint(unsigned int rgba)
{
    imageTint_ = rgba;
}

void GuiButton::ClearImage()
{
    textureId_ = nullptr;
}

void GuiButton::SetColors(
    unsigned int normal,
    unsigned int hovered,
    unsigned int active,
    unsigned int text
)
{
    normalColor_ = normal;
    hoveredColor_ = hovered;
    activeColor_ = active;
    textColor_ = text;
}

void GuiButton::SetTextColor(unsigned int rgba)
{
    textColor_ = rgba;
}
