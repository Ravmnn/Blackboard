#pragma once




namespace bb::editor
{
    class Editor;
}


namespace bb::debug
{




class StatisticsImGui
{
public:
    inline static bool is_open = false;


    static void draw(const editor::Editor& editor) noexcept;


};




}
