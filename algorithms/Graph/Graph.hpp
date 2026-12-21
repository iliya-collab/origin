#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <initializer_list>
#include <memory>
#include <cstddef>

class Graph
{
private:
    
    class Vertex
    {
    private:
    
        std::size_t m_id{};
        int m_value{};
        std::vector<Vertex*> m_adjacent{};
    
    public:
    
        explicit Vertex(std::size_t id, int value, std::initializer_list<Vertex*> adjacent = {});
        ~Vertex();
    
        std::size_t id() const;

        void setValue(int newValue);
        int getValue() const;

        bool addAdjacent(Vertex* v);
        bool removeAdjacent(Vertex* v);
        bool hasAdjacent(Vertex* v);
        const std::vector<Vertex*>& getAdjacent() const;

    };
    
    std::vector<std::unique_ptr<Vertex>> m_vertices{};
    std::size_t m_nextId{0};

public:

    class AdjacencyMatrix 
    {
    public:

        enum class ConnectionVertices
        {
            Off,
            On
        };

    private:

        std::vector<ConnectionVertices> m_matrix{};
        std::size_t m_numberOfVertices{};

    public:

        AdjacencyMatrix() = default;
        AdjacencyMatrix(std::size_t numberOfVertices, std::initializer_list<ConnectionVertices> list);
        AdjacencyMatrix(std::size_t numberOfVertices, std::vector<ConnectionVertices> matrix);
    
        std::size_t size() const noexcept;
        std::size_t vertices() const noexcept;
        ConnectionVertices at(std::size_t row, std::size_t col) const noexcept;

        bool isValidSize() const noexcept;
        bool isSymmetric() const noexcept;
        bool hasZeroDiagonal() const noexcept;


    };

    explicit Graph() = default;
    explicit Graph(const AdjacencyMatrix& mtx);
    ~Graph();

    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
    Graph(Graph&&) noexcept = default;
    Graph& operator=(Graph&&) noexcept = default;

    std::size_t size() const noexcept;

    void addVertex(int value);

    bool addEdge(std::size_t from, std::size_t to);
    bool removeEdge(std::size_t from, std::size_t to);
    bool hasEdge(std::size_t from, std::size_t to);

};

#endif