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
    
        void setValue(int newValue);
        int getValue() const;
        void addAdjacent(Vertex* v);
        const std::vector<Vertex*>& getAdjacent() const;
        std::size_t id() const;

    };
    
    std::vector<std::unique_ptr<Vertex>> m_vertices{};
    bool m_isUndirected{};
    std::size_t m_nextId{0};

    void dfsHelper(const Vertex* current, std::vector<bool>& visited, std::vector<int>& order) const;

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
        bool m_isUndirected{};

    public:

        AdjacencyMatrix() = default;
        AdjacencyMatrix(std::size_t numberOfVertices, std::initializer_list<ConnectionVertices> list, bool undirected = false);
        AdjacencyMatrix(std::size_t numberOfVertices, std::vector<ConnectionVertices> matrix, bool undirected = false);
    
        std::size_t size() const noexcept;
        std::size_t vertices() const noexcept;
        ConnectionVertices at(std::size_t row, std::size_t col) const noexcept;

        bool isValidSize() const noexcept;
        bool isUndirected() const noexcept;
        bool isSymmetric() const noexcept;

    };

    explicit Graph(bool undirected = false);
    explicit Graph(const AdjacencyMatrix& mtx);
    ~Graph();

    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
    Graph(Graph&&) noexcept = default;
    Graph& operator=(Graph&&) noexcept = default;

    std::size_t size() const noexcept;

    std::vector<int> dfs(std::size_t start = 0) const;

    void addVertex(int value);
    bool addEdge(std::size_t from, std::size_t to);

};

#endif