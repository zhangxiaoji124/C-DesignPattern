#include <iostream>
#include <functional>
#include <map>
#include <vector>

template <typename... Args>
class Signal
{
public:
    using Handler = std::function<void(Args...)>;
    using Token = int;
    Token connect(Handler h)
    {
        handlers_[nextId_] = std::move(h);
        return nextId_++;
    }
    void disconnect(Token t)
    {
        handlers_.erase(t);
    }
    void emit(Args... args) const
    {
        for (auto &[id, h] : handlers_)
            h(args...);
    }
    std::size_t size() const { return handlers_.size(); }

private:
    std::map<Token, Handler> handlers_;
    Token nextId_ = 0;
};

int main()
{
    Signal<int> onProgress;
    auto t1 = onProgress.connect([](int ms)
                                 { std::cout << "[进度条]" << ms / 1000 << "秒\n"; });
    auto t2 = onProgress.connect([](int ms)
                                 {
        if(ms%5000==0)std::cout<<"[自动保存] 记录断点\n"; });

    std::cout << "订阅者数量：" << onProgress.size() << "\n";
    onProgress.emit(1000);
    onProgress.emit(5000);

    onProgress.disconnect(t1);
    std::cout << "退订后数量：" << onProgress.size() << "\n";
    onProgress.emit(10000);
}