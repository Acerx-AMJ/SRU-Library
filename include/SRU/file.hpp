#pragma once
#include "SRU/constants.hpp"
#include "raylib.h"
#include <string>
#include <unordered_map>
#include <vector>

// Structures
struct Line {
   Line() = default;
   Line(const std::string &field, const std::string &value)
      : field(field), value(value) {}

   std::string field;
   std::string value;
};

struct Header {
   Header() = default;
   Header(const std::string &name, const std::vector<Line> &lines)
      : name(name), lines(lines) {}

   std::string name;
   std::vector<Line> lines;
};

// File getter functions. getKeyValuePair/VectorFromFile lines are expected
// to be in format KEY=VALUE. Unless read type is set to FILE_RAW, empty keys
// will be ignored. Values can be empty.
std::vector<std::string> getLinesFromFile(const std::string &path, int type = FILE_TRIMMED, const std::string &comment = "");
std::string getRandomLineFromFile(const std::string &path, int type = FILE_TRIMMED, const std::string &comment = "");
std::unordered_map<std::string, std::string> getKeyValuePairFromFile(const std::string &path, const std::string &delimiter = "=", int type = FILE_TRIMMED, const std::string &comment = "");
std::vector<Line> getKeyValueVectorFromFile(const std::string &path, const std::string &delimiter = "=", int type = FILE_TRIMMED, const std::string &comment = "");
std::string getFileContents(const std::string &path);

// File getter in place functions
void getLinesFromFileInPlace(std::vector<std::string> &output, const std::string &path, int type = FILE_TRIMMED, const std::string &comment = "");
void getRandomLineFromFileInPlace(std::string &output, const std::string &path, int type = FILE_TRIMMED, const std::string &comment = "");
void getKeyValuePairFromFileInPlace(std::unordered_map<std::string, std::string> &output, const std::string &path, const std::string &delimiter = "=", int type = FILE_TRIMMED, const std::string &comment = "");
void getKeyValueVectorFromFileInPlace(std::vector<Line> &output, const std::string &path, const std::string &delimiter = "=", int type = FILE_TRIMMED, const std::string &comment = "");
void getFileContentsInPlace(std::string &output, const std::string &path);

// File editing
bool writeKeyValuePairToFile(const std::string &path, const std::unordered_map<std::string, std::string> &map, const std::string &delimiter = "=");
bool writeFile(const std::string &path, const std::string &contents);
bool writeFile(const std::string &path, const std::vector<std::string> &lines);
bool appendFile(const std::string &path, const std::string &contents);
bool appendFile(const std::string &path, const std::vector<std::string> &lines);

bool createDirectory(const std::string &path);
bool deleteFile(const std::string &path);
bool copyFile(const std::string &path, const std::string &destination);
bool moveFile(const std::string &path, const std::string &destination);

// File getters
bool pathExists(const std::string &path);
bool fileExists(const std::string &path);
bool directoryExists(const std::string &path);

// Utility parser. Returns headers with their following config based on
// the following syntax:
// # Comments and empty lines are ignored
// [audio]
// sfx_volume=1
// music_volume=1
//
// [display]
// fullscreen=true
// This would return two headers - audio and display - with their
// corresponding key value pairs. Extract using getValue functions.
std::vector<Header> getHeadersFromConfig(const std::string &path, const std::string &comment = "#", const std::string &headerStart = "[", const std::string &headerEnd = "]", char delimiter = '=');

// Returns 0/BLACK/empty on fail. Optionally sets ok based on success
// of the conversion.
int getIntValue(const std::string &value, bool *ok = nullptr);
float getFloatValue(const std::string &value, bool *ok = nullptr);
bool getBoolValue(const std::string &value, bool *ok = nullptr);
Vector2 getV2Value(const std::string &value, char delimiter = ',', bool *ok = nullptr);
Vector3 getV3Value(const std::string &value, char delimiter = ',', bool *ok = nullptr);
Vector4 getV4Value(const std::string &value, char delimiter = ',', bool *ok = nullptr);
Color getColorValue(const std::string &value, char delimiter = ',', bool *ok = nullptr);
std::vector<int> getIntArrayValue(const std::string &value, char delimiter = ',', bool *ok = nullptr);
std::vector<float> getFloatArrayValue(const std::string &value, char delimiter = ',', bool *ok = nullptr);
std::vector<char> getBoolArrayValue(const std::string &value, char delimiter = ',', bool *ok = nullptr);
std::vector<Line> getDictionaryValue(const std::string &value, char delimiter = ',', char keyValueDelimiter = '=', bool *ok = nullptr);
