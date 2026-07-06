/*
 * grid.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * --------------------------------------------------------------------
 * A 2-D Grid<T> mirroring the CS106B interface: resize, numRows, numCols,
 * inBounds, get/set, and operator[] with both grid[r][c] and grid[loc]
 * syntax. Backed by a flat std::vector.
 *
 * Storage note: std::vector<bool> is bit-packed and cannot hand out real
 * ValueType& references, which Grid<bool> relies on (grid[loc] = true). To
 * keep a uniform reference-returning interface we store bool as unsigned
 * char internally via the StorageType alias; every other type stores itself.
 * Clean-room re-implementation.
 */
#ifndef _stanford_grid_h
#define _stanford_grid_h

#include <initializer_list>
#include <ostream>
#include <type_traits>
#include <vector>
#include "error.h"
#include "gridlocation.h"

template <typename ValueType>
class Grid {
    /* bool -> unsigned char so std::vector gives us real references. */
    using StorageType =
        std::conditional_t<std::is_same_v<ValueType, bool>, unsigned char, ValueType>;

public:
    Grid() = default;

    Grid(int numRows, int numCols, ValueType value = ValueType()) {
        resize(numRows, numCols, value);
    }

    /* Enables Grid<int> g = {{1, 2}, {3, 4}}; every row must be equal length. */
    Grid(std::initializer_list<std::initializer_list<ValueType>> rows) {
        _rows = static_cast<int>(rows.size());
        _cols = (_rows == 0) ? 0 : static_cast<int>(rows.begin()->size());
        for (const auto& row : rows) {
            if (static_cast<int>(row.size()) != _cols) {
                error("Grid: initializer rows must all have the same length");
            }
            for (const auto& v : row) _elements.push_back(static_cast<StorageType>(v));
        }
    }

    void resize(int numRows, int numCols, ValueType value = ValueType()) {
        if (numRows < 0 || numCols < 0) error("Grid::resize: dimensions cannot be negative");
        _rows = numRows;
        _cols = numCols;
        _elements.assign(static_cast<std::size_t>(numRows) * numCols,
                         static_cast<StorageType>(value));
    }

    int numRows() const { return _rows; }
    int numCols() const { return _cols; }
    bool isEmpty() const { return _rows == 0 || _cols == 0; }
    int size() const { return _rows * _cols; }

    bool inBounds(int row, int col) const {
        return row >= 0 && row < _rows && col >= 0 && col < _cols;
    }
    bool inBounds(const GridLocation& loc) const { return inBounds(loc.row, loc.col); }

    ValueType get(int row, int col) const {
        checkIndexes(row, col);
        return static_cast<ValueType>(_elements[index(row, col)]);
    }
    ValueType get(const GridLocation& loc) const { return get(loc.row, loc.col); }

    void set(int row, int col, const ValueType& value) {
        checkIndexes(row, col);
        _elements[index(row, col)] = static_cast<StorageType>(value);
    }
    void set(const GridLocation& loc, const ValueType& value) { set(loc.row, loc.col, value); }

    /* Proxy so grid[row][col] resolves to a real cell reference. */
    class RowRef {
    public:
        RowRef(Grid* g, int r) : _g(g), _r(r) {}
        ValueType& operator[](int col) {
            _g->checkIndexes(_r, col);
            return reinterpret_cast<ValueType&>(_g->_elements[_g->index(_r, col)]);
        }
    private:
        Grid* _g;
        int _r;
    };
    class ConstRowRef {
    public:
        ConstRowRef(const Grid* g, int r) : _g(g), _r(r) {}
        const ValueType& operator[](int col) const {
            _g->checkIndexes(_r, col);
            return reinterpret_cast<const ValueType&>(_g->_elements[_g->index(_r, col)]);
        }
    private:
        const Grid* _g;
        int _r;
    };
    RowRef operator[](int row) { return RowRef(this, row); }
    ConstRowRef operator[](int row) const { return ConstRowRef(this, row); }

    ValueType& operator[](const GridLocation& loc) {
        checkIndexes(loc.row, loc.col);
        return reinterpret_cast<ValueType&>(_elements[index(loc.row, loc.col)]);
    }
    const ValueType& operator[](const GridLocation& loc) const {
        checkIndexes(loc.row, loc.col);
        return reinterpret_cast<const ValueType&>(_elements[index(loc.row, loc.col)]);
    }

    bool operator==(const Grid& o) const {
        return _rows == o._rows && _cols == o._cols && _elements == o._elements;
    }
    bool operator!=(const Grid& o) const { return !(*this == o); }

private:
    int _rows = 0;
    int _cols = 0;
    std::vector<StorageType> _elements;

    std::size_t index(int row, int col) const {
        return static_cast<std::size_t>(row) * _cols + col;
    }
    void checkIndexes(int row, int col) const {
        if (!inBounds(row, col)) {
            error("Grid: location (" + std::to_string(row) + ", " + std::to_string(col) +
                  ") is out of bounds for a " + std::to_string(_rows) + " x " +
                  std::to_string(_cols) + " grid");
        }
    }
};

template <typename ValueType>
std::ostream& operator<<(std::ostream& out, const Grid<ValueType>& grid) {
    out << "{";
    for (int r = 0; r < grid.numRows(); r++) {
        if (r > 0) out << ", ";
        out << "{";
        for (int c = 0; c < grid.numCols(); c++) {
            if (c > 0) out << ", ";
            out << grid.get(r, c);
        }
        out << "}";
    }
    return out << "}";
}

#endif // _stanford_grid_h
