#ifndef ROBOT_ASSERT_H
#define ROBOT_ASSERT_H

#define ASSERT(x, message) rassert(x, __FILE__, __LINE__, message);

#define ASSERT_EQUALS(rightSide, leftSide, message)                            \
  rassert(rightSide == leftSide, __FILE__, __LINE__, message);

#define ASSERT_LESS(right, less, message)                                      \
  rassert(rightSide < leftSide, __FILE__, __LINE__, message);

void rassert(int value, char *fileName, int lineNumber, char *message);

#endif
