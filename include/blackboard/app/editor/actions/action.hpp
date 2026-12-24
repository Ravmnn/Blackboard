#pragma once




namespace bb::editor
{




class Editor;


class Action
{
protected:
    Editor& editor_;


    explicit Action(Editor& editor) noexcept : editor_(editor) {}


public:
    virtual ~Action() = default;


    // A no-op returns false and leaves the redo branch intact.
    virtual bool execute() = 0;
    virtual void revert() = 0;
};




}
