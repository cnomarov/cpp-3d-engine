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
        if (!(lineStream >> recordType))
        {
            throw std::runtime_error{"Empty or malformed record in file: " + filePath};
        }

        if (recordType == 'v')
        {
            double x;
            double y;
            double z;
            std::string extraToken;

            if (!(lineStream >> x >> y >> z) || lineStream >> extraToken)
            {
                throw std::runtime_error{"Malformed vertex in file: " + filePath};
            }

            mesh.vertices.push_back(Vec3{x, y, z});
        }
        else if (recordType == 'f')
        {
            std::uint16_t index0;
            std::uint16_t index1;
            std::uint16_t index2;
            std::string extraToken;

            if (!(lineStream >> index0 >> index1 >> index2) || lineStream >> extraToken)
            {
                throw std::runtime_error{"Malformed index in file: " + filePath};
            }

            mesh.indexList.push_back(index0);
            mesh.indexList.push_back(index1);
            mesh.indexList.push_back(index2);
        }
        else
        {
            throw std::runtime_error{"Record type is of unknown type " + filePath};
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

    if (mesh.vertices.empty())
    {
        throw std::runtime_error{"Mesh vertices are empty " + filePath};
    }

    if (mesh.indexList.empty())
    {
        throw std::runtime_error{"Mesh index list is empty " + filePath};
    }

    return mesh;
}
