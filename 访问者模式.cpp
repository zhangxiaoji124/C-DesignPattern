#include <iostream>
#include <memory>
#include <vector>

class Mesh;
class Light;
class Camera;

class Visitor
{
public:
    virtual ~Visitor() = default;
    virtual void visitMesh(Mesh &) = 0;
    virtual void visitLight(Light &) = 0;
    virtual void visitCamera(Camera &) = 0;
};

class SceneNode
{
public:
    virtual ~SceneNode() = default;
    virtual void accept(Visitor &v) = 0;
};

class Mesh : public SceneNode
{
public:
    void accept(Visitor &v) override { v.visitMesh(*this); }
    int vertexCount = 1024;
};

class Light : public SceneNode
{
public:
    void accept(Visitor &v) override { v.visitLight(*this); }
    int intensity = 80;
};

class Camera : public SceneNode
{
public:
    void accept(Visitor &v) override { v.visitCamera(*this); }
    float fov = 60.0f;
};

class StatsVisitor : public Visitor
{
public:
    void visitMesh(Mesh &m) override
    {
        ++meshes;
        verts += m.vertexCount;
    }
    void visitLight(Light &) override { ++light; }
    void visitCamera(Camera &) { ++cameras; }
    int meshes = 0, light = 0, cameras = 0, verts = 0;
};

class SerializeVisitor : public Visitor
{
public:
    void visitMesh(Mesh &m) override { std::cout << "<mesh verts=\"" << m.vertexCount << "\"/>\n"; }
    void visitLight(Light &l) override { std::cout << "<light intensity=\"" << l.intensity << "\"/>\n"; }
    void visitCamera(Camera &c) override { std::cout << "<camera fov=\"" << c.fov << "\"/>\n"; }
};

;
int main()
{
    std::vector<std::unique_ptr<SceneNode>> scene;
    scene.push_back(std::make_unique<Mesh>());
    scene.push_back(std::make_unique<Mesh>());
    scene.push_back(std::make_unique<Light>());
    scene.push_back(std::make_unique<Camera>());
    StatsVisitor stats;
    for (auto &n : scene)
        n->accept(stats); // 遍历时统一 accept
    std::cout << "统计: " << stats.meshes << " mesh, " << stats.light
              << " light, " << stats.cameras << " camera, " << stats.verts << "顶点\n ";
    std::cout
        << "--- 序列化 ---\n";
    SerializeVisitor ser;
    for (auto &n : scene)
        n->accept(ser);
}