#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>

#include "Graph.hpp"

Graph::AdjacencyMatrix create(const std::filesystem::path& file)
{
    std::ifstream fin{file};
    if (!fin.is_open())
        throw std::runtime_error("Failed to open file");
    
    std::size_t numberOfVertices{};
    if (!(fin >> numberOfVertices))
        throw std::runtime_error("Failed to read number of vertices");

    const std::size_t expectedSize = numberOfVertices * numberOfVertices;
    std::vector<Graph::AdjacencyMatrix::ConnectionVertices> mtxConnections;
    mtxConnections.reserve(expectedSize);

    int v{};
    while (fin >> v)
    {
        if (v != 0 && v != 1)
            throw std::runtime_error("Invalid matrix value: expected 0 or 1");

        mtxConnections.push_back(
            v == 0 ? Graph::AdjacencyMatrix::ConnectionVertices::Off
                   : Graph::AdjacencyMatrix::ConnectionVertices::On
        );
    }

    if (!fin.eof())
        throw std::runtime_error("Failed to parse matrix data");

    if (mtxConnections.size() != expectedSize)
        throw std::runtime_error("Matrix size does not match number of vertices");


    return Graph::AdjacencyMatrix(numberOfVertices, std::move(mtxConnections));
}

int main()
{
    Graph::AdjacencyMatrix mtx;
    
    try
    {
        mtx = create("input.txt");
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    Graph graph(mtx);

    auto data = graph.components();

    auto it = std::max_element(data.begin(), data.end());
    std::cout << "Number of connected components in a graph: " << *it << '\n';

    std::cout << "Assignment of vertices to connected components:\n";
    for (std::size_t i = 0; i < graph.size(); ++i)
        std::cout << i + 1 << " - " << data[i] << '\n';


    std::cout << std::endl;

    return EXIT_SUCCESS;
}