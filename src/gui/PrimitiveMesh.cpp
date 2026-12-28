#include "PrimitiveMesh.h"

#include <cmath>
#include <cstdint>

namespace dragonlair::gui {

namespace {

constexpr float pi = 3.14159265f;

} // namespace

PrimitiveMesh::PrimitiveMesh() : buffer(QOpenGLBuffer::VertexBuffer) {
    // Zelfde volgorde als de enum Shape: Box, Sphere, Cone.
    buildBox();
    ranges[0] = {0, vertexCount()};
    buildSphere();
    ranges[1] = {ranges[0].count, vertexCount() - ranges[0].count};
    buildCone();
    const int coneStart = ranges[1].first + ranges[1].count;
    ranges[2] = {coneStart, vertexCount() - coneStart};
}

void PrimitiveMesh::addTriangle(const QVector3D& a, const QVector3D& b, const QVector3D& c) {
    // Alle vormen liggen rond de oorsprong, dus de normaal moet naar buiten wijzen.
    QVector3D normal = QVector3D::normal(a, b, c);
    if (QVector3D::dotProduct(normal, a + b + c) < 0.0f)
        normal = -normal;

    for (const QVector3D& point : {a, b, c}) {
        for (const float value : {point.x(), point.y(), point.z(), normal.x(), normal.y(), normal.z()})
            vertices.push_back(value);
    }
}

void PrimitiveMesh::buildBox() {
    for (int axis = 0; axis < 3; ++axis) {
        for (const float side : {-0.5f, 0.5f}) {
            const auto corner = [axis, side](float u, float v) {
                QVector3D point;
                point[axis] = side;
                point[(axis + 1) % 3] = u;
                point[(axis + 2) % 3] = v;
                return point;
            };
            addTriangle(corner(-0.5f, -0.5f), corner(0.5f, -0.5f), corner(0.5f, 0.5f));
            addTriangle(corner(-0.5f, -0.5f), corner(0.5f, 0.5f), corner(-0.5f, 0.5f));
        }
    }
}

void PrimitiveMesh::buildSphere() {
    constexpr int rings = 8;
    constexpr int segments = 12;

    const auto point = [](int ring, int segment) {
        const float polar = pi * static_cast<float>(ring) / rings;
        const float around = 2.0f * pi * static_cast<float>(segment) / segments;
        return QVector3D(std::sin(polar) * std::cos(around), std::cos(polar),
                         std::sin(polar) * std::sin(around)) *
               0.5f;
    };

    for (int ring = 0; ring < rings; ++ring) {
        for (int segment = 0; segment < segments; ++segment) {
            // Aan de polen valt één van de twee driehoeken weg.
            if (ring > 0)
                addTriangle(point(ring, segment), point(ring, segment + 1), point(ring + 1, segment));
            if (ring < rings - 1)
                addTriangle(point(ring, segment + 1), point(ring + 1, segment + 1),
                            point(ring + 1, segment));
        }
    }
}

void PrimitiveMesh::buildCone() {
    constexpr int segments = 10;
    const QVector3D top(0.0f, 0.5f, 0.0f);
    const QVector3D center(0.0f, -0.5f, 0.0f);

    const auto point = [](int segment) {
        const float around = 2.0f * pi * static_cast<float>(segment) / segments;
        return QVector3D(std::cos(around) * 0.5f, -0.5f, std::sin(around) * 0.5f);
    };

    for (int segment = 0; segment < segments; ++segment) {
        addTriangle(point(segment), point(segment + 1), top);
        addTriangle(point(segment), point(segment + 1), center);
    }
}

void PrimitiveMesh::upload(QOpenGLFunctions& gl) {
    vertexArray.create();
    vertexArray.bind();
    buffer.create();
    buffer.bind();
    buffer.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

    constexpr int stride = 6 * sizeof(float);
    gl.glEnableVertexAttribArray(0);
    gl.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
    gl.glEnableVertexAttribArray(1);
    gl.glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                             reinterpret_cast<const void*>(std::uintptr_t{3 * sizeof(float)}));
    vertexArray.release();
    buffer.release();
}

void PrimitiveMesh::draw(QOpenGLFunctions& gl, Shape shape) {
    const Range& range = ranges[static_cast<std::size_t>(shape)];
    gl.glDrawArrays(GL_TRIANGLES, range.first, range.count);
}

void PrimitiveMesh::destroy() {
    vertexArray.destroy();
    buffer.destroy();
}

} // namespace dragonlair::gui
