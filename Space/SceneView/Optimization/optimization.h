#ifndef OPTIMIZATION_H
#define OPTIMIZATION_H

#include <QList>

class AbstractDrawableItem;

class Optimization {
public:
    using ListIterator = QList<std::shared_ptr<AbstractDrawableItem>>::Iterator;
    using AbstractAdvanceObjectVector = QVector<std::shared_ptr<AbstractDrawableItem>>;
    std::vector<ListIterator> v;

public:
    Optimization();

    void calcuate(AbstractAdvanceObjectVector &vec);
    size_t size() const;
    ListIterator& operator[](int index);

private:
    const int m_nThreads;
    const int m_nMin;
};

#endif // OPTIMIZATION_H
