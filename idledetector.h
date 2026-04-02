#ifndef IDLEDETECTOR_H
#define IDLEDETECTOR_H

#include <QtGlobal>

class IdleDetector
{
public:
    quint64 getIdleMilliseconds() const;
    quint64 getIdleSeconds() const;
    bool isUserIdle(quint64 thresholdSeconds) const;
};

#endif // IDLEDETECTOR_H
