#include "DirectedGraph.hpp"
#include <stdexcept>
#include <algorithm>

// ------------------   Vertex  ------------------ 

void DirectedGraph::Vertex::setValue(int newValue) 
{
    m_value = newValue;
}

int DirectedGraph::Vertex::getValue() const 
{
    return m_value;
}

bool DirectedGraph::Vertex::addAdjacent(Vertex* v)
{
    if (!v)
        return false;

    if (std::find(m_adjacents.begin(), m_adjacents.end(), v) != m_adjacents.end())
        return false;

    m_adjacents.push_back(v);
    return true;
}

bool DirectedGraph::Vertex::removeAdjacent(Vertex* v)
{
    if (!v)
        return false;

    auto it = std::find(m_adjacents.begin(), m_adjacents.end(), v);
    if (it == m_adjacents.end())
        return false;

    m_adjacents.erase(it);
    return true;
}

bool DirectedGraph::Vertex::hasAdjacent(Vertex* v) const
{
    if (!v)
        return false;

    return std::find(m_adjacents.begin(), m_adjacents.end(), v) != m_adjacents.end();
}

const std::vector<DirectedGraph::Vertex*>& DirectedGraph::Vertex::getAdjacents() const
{
    return m_adjacents;
}

std::vector<const DirectedGraph::Vertex*> DirectedGraph::Vertex::adjacents() const
{
    return {m_adjacents.begin(), m_adjacents.end()};
}

DirectedGraph::Vertex::Vertex(int value)
    : m_value{value} {}

DirectedGraph::Vertex::~Vertex() = default;

// -----------------------------------------------------------------------------------

// ------------------   AdjacencyMatrix  ------------------ 

DirectedGraph::AdjacencyMatrix::AdjacencyMatrix(std::size_t numberOfVertices, std::initializer_list<ConnectionVertices> list)
    : m_matrix(list), m_numberOfVertices(numberOfVertices) {}

DirectedGraph::AdjacencyMatrix::AdjacencyMatrix(std::size_t numberOfVertices, std::vector<ConnectionVertices> matrix)
    : m_matrix(std::move(matrix)), m_numberOfVertices(numberOfVertices) {}

bool DirectedGraph::AdjacencyMatrix::isValidSize() const noexcept
{
    const std::size_t n = m_numberOfVertices;

    if (n == 0)
        return m_matrix.empty();

    return m_matrix.size() / n == n && m_matrix.size() % n == 0;
}

bool DirectedGraph::AdjacencyMatrix::hasZeroDiagonal() const noexcept
{
    const std::size_t n = m_numberOfVertices;
    for (std::size_t i = 0; i < n; ++i)
    {
        if (m_matrix[i * n + i] != ConnectionVertices::Off)
            return false;
    }

    return true;
}


DirectedGraph::AdjacencyMatrix::ConnectionVertices DirectedGraph::AdjacencyMatrix::at(std::size_t row, std::size_t col) const noexcept
{
    return m_matrix[row * m_numberOfVertices + col];
}

std::size_t DirectedGraph::AdjacencyMatrix::size() const noexcept
{
    return m_matrix.size();
}

std::size_t DirectedGraph::AdjacencyMatrix::vertices() const noexcept
{
    return m_numberOfVertices;
}

// -----------------------------------------------------------------------------------

DirectedGraph::~DirectedGraph() = default;

DirectedGraph::DirectedGraph(const AdjacencyMatrix& mtx)
{
    if (!mtx.isValidSize())
    {
        throw std::invalid_argument("Adjacency matrix size does not match vertex count");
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
        for (std::size_t j = 0; j < n; ++j)
        {
            if (i != j && mtx.at(i, j) != AdjacencyMatrix::ConnectionVertices::Off)
            {
                addEdge(i, j);
            }
        }
    }

}

std::size_t DirectedGraph::size() const noexcept
{
    return m_vertices.size();
}

std::vector<const DirectedGraph::Vertex*> DirectedGraph::data() const
{
    std::vector<const Vertex*> result;
    result.reserve(m_vertices.size());

    for (const auto& vertex : m_vertices)
    {
        if (vertex)
        {
            result.push_back(vertex.get());
        }
    }

    return result;
}

void DirectedGraph::addVertex(int value, std::initializer_list<std::size_t> adjacentIndices)
{
    const std::size_t newIdx = m_vertices.size();
    m_vertices.emplace_back(std::unique_ptr<Vertex>(new Vertex(value)));

    for (std::size_t to : adjacentIndices)
    {
        addEdge(newIdx, to);
    }
}

const DirectedGraph::Vertex* DirectedGraph::getVertex(std::size_t idx) const
{
    if (idx >= m_vertices.size() || !m_vertices[idx])
        return nullptr;

    return m_vertices[idx].get();
}

bool DirectedGraph::removeVertex(std::size_t idx)
{
    if (idx >= m_vertices.size() || !m_vertices[idx])
        return false;

    Vertex* trg = m_vertices[idx].get();
    for (auto& v : m_vertices)
    {
        if (v && v.get() != trg)
            v->removeAdjacent(trg);
    }

    m_vertices[idx].reset();
    return true;
}

bool DirectedGraph::addEdge(std::size_t from, std::size_t to)
{
    if (from >= m_vertices.size() || to >= m_vertices.size())
        return false;

    Vertex* vFrom = m_vertices[from].get();
    Vertex* vTo = m_vertices[to].get();

    if (!vFrom || !vTo || vFrom == vTo)
        return false;

    if (!vFrom->addAdjacent(vTo))
        return false;

    return true;
}

bool DirectedGraph::removeEdge(std::size_t from, std::size_t to)
{
    if (from >= m_vertices.size() || to >= m_vertices.size())
        return false;

    Vertex* vFrom = m_vertices[from].get();
    Vertex* vTo = m_vertices[to].get();

    if (!vFrom || !vTo || vFrom == vTo)
        return false;

    const bool removed = vFrom->removeAdjacent(vTo);

    return removed;
}

bool DirectedGraph::hasEdge(std::size_t from, std::size_t to) const
{
    if (from >= m_vertices.size() || to >= m_vertices.size())
        return false;

    Vertex* vFrom = m_vertices[from].get();
    Vertex* vTo = m_vertices[to].get();

    if (!vFrom || !vTo || vFrom == vTo)
        return false;

    return vFrom->hasAdjacent(vTo);
}

std::vector<const DirectedGraph::Vertex*> DirectedGraph::adjacents(std::size_t idx) const
{
    std::vector<const Vertex*> res;

    if (idx >= m_vertices.size() || !m_vertices[idx])
        return res;

    const auto& neighbors = m_vertices[idx]->getAdjacents();

    res.reserve(neighbors.size());
    for (const Vertex* v : neighbors)
    {
        if (v)
        {
            res.push_back(v);
        }
    }

    return res;
}

void DirectedGraph::dfsHelper(const Vertex* current, std::unordered_set<const Vertex*>& visited, std::vector<const Vertex*>& order) const
{
    if (!current || !visited.insert(current).second)
        return;
        
    for (const Vertex* neighbor : current->getAdjacents())
    {
        if (!visited.contains(neighbor))
            dfsHelper(neighbor, visited, order);
    }

    order.insert(order.begin(), current);
}

std::vector<const DirectedGraph::Vertex*> DirectedGraph::dfs(std::size_t start) const
{
    std::vector<const Vertex*> order;
    if (start >= m_vertices.size() || !m_vertices[start])
        return order;

    std::unordered_set<const Vertex*> visited;
    visited.reserve(m_vertices.size());
    order.reserve(m_vertices.size());

    dfsHelper(m_vertices[start].get(), visited, order);
    return order;
}

std::vector<const DirectedGraph::Vertex*> DirectedGraph::dfsAll() const
{
    std::vector<const Vertex*> order;
    std::unordered_set<const Vertex*> visited;
    visited.reserve(m_vertices.size());
    order.reserve(m_vertices.size());

    for (const auto& vertex : m_vertices)
    {
        if (vertex)
        {
            dfsHelper(vertex.get(), visited, order);
        }
    }

    return order;
}
