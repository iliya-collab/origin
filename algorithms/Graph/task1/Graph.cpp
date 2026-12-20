#include "Graph.hpp"
#include <stdexcept>

// ------------------   Vertex  ------------------ 

void Graph::Vertex::setValue(int newValue) 
{
    m_value = newValue;
}

int Graph::Vertex::getValue() const 
{
    return m_value;
}

void Graph::Vertex::addAdjacent(Vertex* v)
{
    if (!v)
        return;
    m_adjacent.push_back(v);
}

const std::vector<Graph::Vertex*>& Graph::Vertex::getAdjacent() const
{
    return m_adjacent;
}

Graph::Vertex::Vertex(std::size_t id, int value, std::initializer_list<Vertex*> adjacent)
    : m_value{value}, m_id{id}
{
    m_adjacent.reserve(adjacent.size());
    for (auto* v : adjacent)
        addAdjacent(v);
}

std::size_t Graph::Vertex::id() const
{
    return m_id;
}

Graph::Vertex::~Vertex() = default;

// -----------------------------------------------------------------------------------

// ------------------   AdjacencyMatrix  ------------------ 

Graph::AdjacencyMatrix::AdjacencyMatrix(std::size_t numberOfVertices, std::initializer_list<ConnectionVertices> list, bool undirected)
    : m_matrix(list), m_numberOfVertices(numberOfVertices), m_isUndirected(undirected) {}

Graph::AdjacencyMatrix::AdjacencyMatrix(std::size_t numberOfVertices, std::vector<ConnectionVertices> matrix, bool undirected)
    : m_matrix(matrix), m_numberOfVertices(numberOfVertices), m_isUndirected(undirected) {}

bool Graph::AdjacencyMatrix::isValidSize() const noexcept
{
    const std::size_t n = m_numberOfVertices;

    if (n == 0)
        return m_matrix.empty();

    return m_matrix.size() / n == n && m_matrix.size() % n == 0;
}

bool Graph::AdjacencyMatrix::isUndirected() const noexcept
{
    return m_isUndirected;
}

bool Graph::AdjacencyMatrix::isSymmetric() const noexcept
{
    if (!isValidSize())
        return false;

    const std::size_t n = m_numberOfVertices;
    for (std::size_t i = 0; i < n; ++i)
    {
        for (std::size_t j = i + 1; j < n; ++j)
        {
            if (m_matrix[i * n + j] != m_matrix[j * n + i])
                return false;
        }
    }

    return true;

}

Graph::AdjacencyMatrix::ConnectionVertices Graph::AdjacencyMatrix::at(std::size_t row, std::size_t col) const noexcept
{
    return m_matrix[row * m_numberOfVertices + col];
}

std::size_t Graph::AdjacencyMatrix::size() const noexcept
{
    return m_matrix.size();
}

std::size_t Graph::AdjacencyMatrix::vertices() const noexcept
{
    return m_numberOfVertices;
}

// -----------------------------------------------------------------------------------

Graph::Graph(bool undirected)
    : m_isUndirected{undirected} {}

Graph::~Graph() = default;

Graph::Graph(const AdjacencyMatrix& mtx)
{
    if (!mtx.isValidSize())
    {
        throw std::invalid_argument("Adjacency matrix size does not match vertex count");
    }
    
    if (mtx.isUndirected() && !mtx.isSymmetric())
    {
        throw std::invalid_argument("Undirected adjacency matrix must be symmetric");
    }
    
    const std::size_t n = mtx.vertices();
    m_vertices.reserve(n);
    for (std::size_t i = 0; i < n; ++i)
    {
        addVertex(static_cast<int>(i + 1));
    }
    
    m_isUndirected = mtx.isUndirected();

    for (std::size_t i = 0; i < n; ++i)
    {
        const std::size_t startCol = m_isUndirected ? i : 0;
        for (std::size_t j = startCol; j < n; ++j)
        {
            if (mtx.at(i, j) != AdjacencyMatrix::ConnectionVertices::Off)
            {
                addEdge(i, j);
            }
        }
    }

}

void Graph::dfsHelper(const Vertex* current, std::vector<bool>& visited, std::vector<int>& order) const
{
    if (!current)
        return;

    const std::size_t id = current->id();
    if (visited[id])
        return;

    visited[id] = true;
    order.push_back(current->getValue());

    for (const Vertex* neighbor : current->getAdjacent())
    {
        dfsHelper(neighbor, visited, order);
    }
}

std::vector<int> Graph::dfs(std::size_t start) const
{
    std::vector<int> order;
    if (start >= m_vertices.size())
        return order;

    std::vector<bool> visited(m_nextId, false);
    order.reserve(m_vertices.size());

    dfsHelper(m_vertices[start].get(), visited, order);
    return order;
}

std::size_t Graph::size() const noexcept
{
    return m_vertices.size();
}

void Graph::addVertex(int value)
{
    m_vertices.emplace_back(std::make_unique<Vertex>(m_nextId++, value));
}

bool Graph::addEdge(std::size_t from, std::size_t to)
{
    if (from >= m_vertices.size() || to >= m_vertices.size())
        return false;

    m_vertices[from]->addAdjacent(m_vertices[to].get());

    if (m_isUndirected && from != to)
    {
        m_vertices[to]->addAdjacent(m_vertices[from].get());    
    }
    
    return true;
}