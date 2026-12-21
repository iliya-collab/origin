#include "Graph.hpp"
#include <stdexcept>
#include <algorithm>

// ------------------   Vertex  ------------------ 

void Graph::Vertex::setValue(int newValue) 
{
    m_value = newValue;
}

int Graph::Vertex::getValue() const 
{
    return m_value;
}

bool Graph::Vertex::addAdjacent(Vertex* v)
{
    if (!v)
        return false;

    if (std::find(m_adjacent.begin(), m_adjacent.end(), v) != m_adjacent.end())
        return false;

    m_adjacent.push_back(v);
    return true;
}

bool Graph::Vertex::removeAdjacent(Vertex* v)
{
    if (!v)
        return false;

    auto it = std::find(m_adjacent.begin(), m_adjacent.end(), v);
    if (it != m_adjacent.end())
        return false;

    m_adjacent.erase(it);
    return true;
}

bool Graph::Vertex::hasAdjacent(Vertex* v)
{
    if (!v)
        return false;

    auto it = std::find(m_adjacent.begin(), m_adjacent.end(), v);
    if (it != m_adjacent.end())
        return false;

    return true;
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

Graph::AdjacencyMatrix::AdjacencyMatrix(std::size_t numberOfVertices, std::initializer_list<ConnectionVertices> list)
    : m_matrix(list), m_numberOfVertices(numberOfVertices) {}

Graph::AdjacencyMatrix::AdjacencyMatrix(std::size_t numberOfVertices, std::vector<ConnectionVertices> matrix)
    : m_matrix(std::move(matrix)), m_numberOfVertices(numberOfVertices) {}

bool Graph::AdjacencyMatrix::isValidSize() const noexcept
{
    const std::size_t n = m_numberOfVertices;

    if (n == 0)
        return m_matrix.empty();

    return m_matrix.size() / n == n && m_matrix.size() % n == 0;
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

bool Graph::AdjacencyMatrix::hasZeroDiagonal() const noexcept
{
    const std::size_t n = m_numberOfVertices;
    for (std::size_t i = 0; i < n; ++i)
    {
        if (m_matrix[i * n + i] != ConnectionVertices::Off)
            return false;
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

Graph::~Graph() = default;

Graph::Graph(const AdjacencyMatrix& mtx)
{
    if (!mtx.isValidSize())
    {
        throw std::invalid_argument("Adjacency matrix size does not match vertex count");
    }

    if (!mtx.isSymmetric())
    {
        throw std::invalid_argument("Adjacency matrix must be symmetric");
    }

    if (!mtx.hasZeroDiagonal())
    {
        throw std::invalid_argument("Adjacency matrix diagonal must be empty (no self-loops)");
    }
    
    const std::size_t n = mtx.vertices();
    m_vertices.reserve(n);
    for (std::size_t i = 0; i < n; ++i)
    {
        addVertex(static_cast<int>(i + 1));
    }
    
    for (std::size_t i = 0; i < n; ++i)
    {
        const std::size_t startCol = i;
        for (std::size_t j = startCol; j < n; ++j)
        {
            if (mtx.at(i, j) != AdjacencyMatrix::ConnectionVertices::Off)
            {
                addEdge(i, j);
            }
        }
    }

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

    Vertex* vFrom = m_vertices[from].get();
    Vertex* vTo = m_vertices[to].get();

    if (!vFrom || !vTo || vFrom == vTo)
        return false;

    if (!vFrom->addAdjacent(vTo))
        return false;

    if (!vTo->addAdjacent(vFrom))
        return false;

    return true;
}

bool Graph::removeEdge(std::size_t from, std::size_t to)
{
    if (from >= m_vertices.size() || to >= m_vertices.size())
        return false;

    Vertex* vFrom = m_vertices[from].get();
    Vertex* vTo = m_vertices[to].get();

    if (!vFrom || !vTo || vFrom == vTo)
        return false;

    const bool removedFrom = vFrom->removeAdjacent(vTo);
    const bool removedTo = vTo->removeAdjacent(vFrom);

    return removedFrom || removedTo;
}

bool Graph::hasEdge(std::size_t from, std::size_t to)
{
    if (from >= m_vertices.size() || to >= m_vertices.size())
        return false;

    Vertex* vFrom = m_vertices[from].get();
    Vertex* vTo = m_vertices[to].get();

    if (!vFrom || !vTo || vFrom == vTo)
        return false;

    if (vFrom->getAdjacent().size() <= vTo->getAdjacent().size())
        return vFrom->hasAdjacent(vTo);

    return vTo->hasAdjacent(vFrom);
}