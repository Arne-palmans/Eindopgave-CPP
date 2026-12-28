#ifndef DRAGONLAIR_PRIMITIVEMESH_H
#define DRAGONLAIR_PRIMITIVEMESH_H

#include <array>
#include <vector>

#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLVertexArrayObject>
#include <QVector3D>

#include "MonsterModel.h"

namespace dragonlair::gui {

// Bewaart een kubus, bol en kegel in één buffer op de videokaart.
class PrimitiveMesh {
public:
    PrimitiveMesh();

    // Deze functies hebben een actieve OpenGL-context nodig.
    void upload(QOpenGLFunctions& gl);
    void bind() { vertexArray.bind(); }
    void release() { vertexArray.release(); }
    void draw(QOpenGLFunctions& gl, Shape shape);
    void destroy();

private:
    struct Range {
        int first = 0;
        int count = 0;
    };

    // Per hoekpunt: positie (x, y, z) en normaal (x, y, z).
    std::vector<float> vertices;
    std::array<Range, 3> ranges;
    QOpenGLBuffer buffer;
    QOpenGLVertexArrayObject vertexArray;

    void addTriangle(const QVector3D& a, const QVector3D& b, const QVector3D& c);
    void buildBox();
    void buildSphere();
    void buildCone();
    int vertexCount() const { return static_cast<int>(vertices.size() / 6); }
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_PRIMITIVEMESH_H
