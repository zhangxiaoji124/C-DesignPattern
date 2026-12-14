#include <iostream>
#include <memory>
#include <stack>
#include <vector>

// 命令接口
class Command
{
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string name() = 0;
};

class Player
{
public:
    void play()
    {
        std::cout << "播放\n";
        state_ = "playing";
    }
    void pause()
    {
        std::cout << "暂停\n";
        state_ = "paused";
    }
    void seek(int ms)
    {
        std::cout << "跳转到" << ms << "ms\n";
        lastPos_ = ms;
    }
    int pos() const { return lastPos_; }
    std::string state() const { return state_; }

private:
    std::string state_ = "stopped";
    int lastPos_ = 0;
};

class PlayCommand : public Command
{
public:
    explicit PlayCommand(Player &p) : p_(p) {}
    void execute() override { p_.play(); }
    void undo() override { p_.pause(); }
    std::string name() override { return "播放"; }

private:
    Player &p_;
};
class SeekCommand : public Command
{
public:
    SeekCommand(Player &p, int to) : p_(p), target_(to) {}
    void execute() override
    {
        prevPos_ = p_.pos();
        p_.seek(target_);
        lastKnownPos_ = target_;
    }
    void undo() { p_.seek(prevPos_); }
    std::string name() { return "跳转"; }

private:
    Player &p_;
    int target_;
    int prevPos_ = 0;
    static inline int lastKnownPos_ = 0;
};

class Remote
{
public:
    void press(std::shared_ptr<Command> cmd)
    {
        cmd->execute();
        history_.push(cmd);
    }

    void pressundo()
    {
        if (history_.empty())
            return;
        auto cmd = history_.top();
        history_.pop();
        std::cout << "撤销";
        cmd->undo();
    }

private:
    std::stack<std::shared_ptr<Command>> history_;
};

int main()
{
    Player p;
    Remote r;
    r.press(std::make_shared<PlayCommand>(p));
    r.press(std::make_shared<SeekCommand>(p, 30000));
    r.pressundo();
    r.pressundo();
    std::cout << "当前状态" << p.state() << "\n";
}
