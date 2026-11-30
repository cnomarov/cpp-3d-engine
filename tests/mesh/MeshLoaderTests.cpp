#include <engine/mesh/MeshLoader.hpp>

#include <cassert>
#include <stdexcept>
#include <string>

void testMissingFileThrows()
{
    bool errorThrown = false;

    try
    {
        MeshLoader::loadFromFile("missing-mesh-file-for-test.mesh");
    }
    catch (const std::runtime_error &)
    {
        errorThrown = true;
    }

    assert(errorThrown);
}

void testInvalidHeaderThrows()
{
    bool errorThrown = false;
    try
    {
        MeshLoader::loadFromFile("tests/mesh/data/invalid_header.mesh");
    }
    catch (const std::runtime_error &)
    {
        errorThrown = true;
    }
    assert(errorThrown);
}

void testSuccessfulHeader()
{
    bool errorThrown = false;
    try
    {
        const Mesh mesh = MeshLoader::loadFromFile("tests/mesh/data/valid_triangle.mesh");
        assert(mesh.vertices.size() == 3);
        assert(mesh.indexList.size() == 3);

        constexpr double epsilon = 0.000000001;
        assert(mesh.vertices[0].approximatelyEquals(Vec3{0.0, 1.0, 0.0}, epsilon));
        assert(mesh.vertices[1].approximatelyEquals(Vec3{-1.0, -1.0, 0.0}, epsilon));
        assert(mesh.vertices[2].approximatelyEquals(Vec3{1.0, -1.0, 0.0}, epsilon));

        assert(mesh.indexList[0] == 0);
        assert(mesh.indexList[1] == 1);
        assert(mesh.indexList[2] == 2);
    }
    catch (const std::runtime_error &)
    {
        errorThrown = true;
    }
    assert(!errorThrown);
}

void testOutOfRangeIndexThrows()
{
    bool outOfRangeErrorThrown = false;
    try
    {
        MeshLoader::loadFromFile("tests/mesh/data/invalid_index.mesh");
    }
    catch (const std::runtime_error &error)
    {
        const std::string message{error.what()};
        outOfRangeErrorThrown = message.find("outside the vertex list") != std::string::npos;
    }
    assert(outOfRangeErrorThrown);
}

int main()
{
    testMissingFileThrows();
    testInvalidHeaderThrows();
    testSuccessfulHeader();
    testOutOfRangeIndexThrows();
    return 0;
}
