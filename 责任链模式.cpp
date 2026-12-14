#include <iostream>
#include <memory>
#include <string>

class DecodeHandler
{
public:
    virtual ~DecodeHandler() = default;
    DecodeHandler &next(std::shared_ptr<DecodeHandler> n)
    {
        next_ = std::move(n);
        return *this;
    }

    virtual bool handle(const std::string &codec)
    {
        if (next_)
            return next_->handle(codec);
        std::cout << "链尾：无人能处理。" << codec << "\n";
        return false;
    }

protected:
    std::shared_ptr<DecodeHandler> next_;
};

class HwDecodeHandler : public DecodeHandler
{
public:
    bool handle(const std::string &codec) override
    {
        if (codec == "h264")
        {
            std::cout << "[硬件编码] 支持" << codec << ", 走GPU\n";
            return true;
        }
        std::cout << "[硬件编码]不支持" << codec << ",传给下一个\n";
        return DecodeHandler::handle(codec);
    }
};

class SwDecoderHandler : public DecodeHandler
{
public:
    bool handle(const std::string &codec) override
    {
        std::cout << "[软解] 尝试" << codec << "\n";
        return true;
    }
};

int main()
{
    auto hw = std::make_shared<HwDecodeHandler>();
    auto sw = std::make_shared<SwDecoderHandler>();
    hw->next(sw);
    std::cout << "--请求h264--\n";
    hw->handle("h264");
    std::cout << "--请求hevc--\n";
    hw->handle("hevc");
}
