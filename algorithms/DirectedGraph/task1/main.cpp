#include <iostream>
#include <fstream>
#include <filesystem>

#include "DirectedGraph.hpp"

DirectedGraph::AdjacencyMatrix create(const std::filesystem::path& file)
{
    std::ifstream fin{file};
    if (!fin.is_open())
        throw std::runtime_error("Failed to open file");
    
    std::size_t numberOfVertices{};
    if (!(fin >> numberOfVertices))
        throw std::runtime_error("Failed to read number of vertices");

    const std::size_t expectedSize = numberOfVertices * numberOfVertices;
    std::vector<DirectedGraph::AdjacencyMatrix::ConnectionVertices> mtxConnections;
    mtxConnections.reserve(expectedSize);

    int v{};
    while (fin >> v)
    {
        if (v != 0 && v != 1)
            throw std::runtime_error("Invalid matrix value: expected 0 or 1");

        mtxConnections.push_back(
            v == 0 ? DirectedGraph::AdjacencyMatrix::ConnectionVertices::Off
                   : DirectedGraph::AdjacencyMatrix::ConnectionVertices::On
        );
    }

    if (!fin.eof())
        throw std::runtime_error("Failed to parse matrix data");

    if (mtxConnections.size() != expectedSize)
        throw std::runtime_error("Matrix size does not match number of vertices");


    return DirectedGraph::AdjacencyMatrix(numberOfVertices, std::move(mtxConnections));
}

int main()
{
    DirectedGraph::AdjacencyMatrix mtx;
    
    try
    {
        mtx = create("input.txt");
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    DirectedGraph graph(mtx);

    for (const auto* v : graph.data())
    {
        std::cout << v->getValue() << ": ";
        auto adjs = v->adjacents();
        if (!adjs.empty())
        {
            for (const auto* adj : adjs)
            {
                std::cout << adj->getValue() << ' ';
            }
        }
        else
        {
            std::cout << "none";
        }
        std::cout << std::endl;
    }

    return EXIT_SUCCESS;
}