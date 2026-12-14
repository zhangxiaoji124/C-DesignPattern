#include <iostream>
#include <memory>
#include <vector>
#include <string>

class ScreenNode
{
public:
    virtual ~ScreenNode() = default;
    virtual void draw() const = 0;
    virtual void add(std::unique_ptr<ScreenNode>) {}
    virtual std::string name() const = 0;
};

class MeshNode : public ScreenNode
{
public:
    explicit MeshNode(std::string n) : name_(std::move(n)) {}
    void draw() const override
    {
        std::cout << " 绘制Mesh:" << name_ << "\n";
    }
    std::string name() const override { return name_; }

private:
    std::string name_;
};

class GroupNode : public ScreenNode
{
public:
    explicit GroupNode(std::string n) : name_(std::move(n)) {}
    void add(std::unique_ptr<ScreenNode> child) override
    {
        child_.push_back(std::move(child));
    }
    void draw() const override
    {
        std::cout << "进入 Group:" << name_ << "\n";
        for (const auto &c : child_)
            c->draw();
        std::cout << "离开 Group:" << name_ << "\n";
    }
    std::string name() const override { return name_; }

private:
    std::string name_;
    std::vector<std::unique_ptr<ScreenNode>> child_;
};

int main()
{
    auto root = std::make_unique<GroupNode>("root");
    auto car = std::make_unique<GroupNode>("car");

    car->add(std::make_unique<MeshNode>("body"));
    car->add(std::make_unique<MeshNode>("whales"));

    root->add(std::move(car));
    root->add(std::make_unique<MeshNode>("Group"));

    root->draw();
}