#pragma once




namespace bb
{




class Initializable
{
private:
    bool initialized_ = false;


public:
    void initialize() noexcept { initialize_impl(); }

    void initialize_if_uninitialized() noexcept
    {
        if (!initialized_)
            initialize();
    }


    [[nodiscard]] bool initialized() const noexcept { return initialized_; }


protected:
    virtual void initialize_impl() noexcept { initialized_ = true; }
};




}
