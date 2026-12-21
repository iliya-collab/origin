#ifndef DIRECTEDGRAPH_HPP
#define DIRECTEDGRAPH_HPP

#include <vector>
#include <initializer_list>
#include <memory>
#include <cstddef>
#include <unordered_set>

class DirectedGraph
{
public:
    
    class Vertex
    {
    private:

        friend class DirectedGraph;

        int m_value{};
        std::vector<Vertex*> m_adjacents{};
        
        explicit Vertex(int value);

        void setValue(int newValue);
        bool addAdjacent(Vertex* v);
        bool removeAdjacent(Vertex* v);
        const std::vector<Vertex*>& getAdjacents() const;
    
    public:
    
        ~Vertex();
    
        Vertex(const Vertex&) = delete;
        Vertex& operator=(const Vertex&) = delete;
        Vertex(Vertex&&) = delete;
        Vertex& operator=(Vertex&&) = delete;

        int getValue() const;
        bool hasAdjacent(Vertex* v) const;
        std::vector<const Vertex*> adjacents() const;

    };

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
        bool hasZeroDiagonal() const noexcept;

    };

private:

    std::vector<std::unique_ptr<Vertex>> m_vertices{};

    void dfsHelper(const Vertex* current, std::unordered_set<const Vertex*>& visited, std::vector<const Vertex*>& order) const;

public:

    explicit DirectedGraph() = default;
    explicit DirectedGraph(const AdjacencyMatrix& mtx);
    ~DirectedGraph();

    DirectedGraph(const DirectedGraph&) = delete;
    DirectedGraph& operator=(const DirectedGraph&) = delete;
    DirectedGraph(DirectedGraph&&) noexcept = default;
    DirectedGraph& operator=(DirectedGraph&&) noexcept = default;

    std::size_t size() const noexcept;
    std::vector<const Vertex*> data() const;

    void addVertex(int value, std::initializer_list<std::size_t> adjacentIndices = {});
    bool removeVertex(std::size_t idx);
    const Vertex* getVertex(std::size_t idx) const;

    bool addEdge(std::size_t from, std::size_t to);
    bool removeEdge(std::size_t from, std::size_t to);
    bool hasEdge(std::size_t from, std::size_t to) const;

    std::vector<const Vertex*> adjacents(std::size_t idx) const;

    std::vector<const Vertex*> dfs(std::size_t start) const;
    std::vector<const Vertex*> dfsAll() const;

};

#endif