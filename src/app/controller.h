#if !defined(APP_CONTROLLER_H)
#define APP_CONTROLLER_H

#include "app/notes.h"

void updateController(const Notes& notes, int mapping);

void setupController();

std::string getMappingName(int mapping);

#endif // !defined(APP_CONTROLLER_H)
