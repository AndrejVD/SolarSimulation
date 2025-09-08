#include "optimization.h"

#include <QDebug>
#include <QThread>

Optimization::Optimization()
    : v()
    , m_nThreads(QThread::idealThreadCount())
    , m_nMin(310) {}

void Optimization::calcuate(AbstractAdvanceObjectVector& vec) {
    int div = vec.size() / m_nThreads + 1;
    int n = (m_nMin < div ? div : m_nMin);

    v.clear();

    for (auto it = vec.begin(); it < vec.end(); it += n)
        v.push_back(it);

    if (v.back() != vec.end())
        v.push_back(vec.end());
}

size_t Optimization::size() const {
    return v.size();
}

Optimization::ListIterator& Optimization::operator[](int index) {
    return v[index];
}

