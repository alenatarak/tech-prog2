#ifndef TEXT_PROCESSOR_H
#define TEXT_PROCESSOR_H

#include <string>

class TextProcessor {
public:
    static std::string process(const std::string& text);
    static void processFile(const std::string& path);
};

#endif
