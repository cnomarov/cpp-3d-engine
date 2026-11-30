#include <engine/mesh/MeshLoader.hpp>

#include <fstream>
#include <stdexcept>
#include <sstream>

Mesh MeshLoader::loadFromFile(const std::string &filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        throw std::runtime_error{"Failed to open mesh file: " + filePath};
    }

    std::string header;
    std::getline(file, header);
    if (header != "mesh 1")
    {
        throw std::runtime_error{"The header is invalid, it should be mesh 1"};
    }

    Mesh mesh{};
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream lineStream{line};

        char recordType;
        lineStream >> recordType;

        if (recordType == 'v')
        {
            double x;
            double y;
            double z;
            lineStream >> x >> y >> z;

            mesh.vertices.push_back(Vec3{x, y, z});
        }

        if (recordType == 'f')
        {
            std::uint16_t index0;
            std::uint16_t index1;
            std::uint16_t index2;
            lineStream >> index0 >> index1 >> index2;

            mesh.indexList.push_back(index0);
            mesh.indexList.push_back(index1);
            mesh.indexList.push_back(index2);
        }
    }

    for (const std::uint16_t index : mesh.indexList)
    {
        if (static_cast<std::size_t>(index) >= mesh.vertices.size())
        {
            throw std::runtime_error{
                "Mesh index " + std::to_string(index) +
                " is outside the vertex list in file: " + filePath};
        }
    }

    return mesh;
}
