#pragma once
#include <raylib.h>
#include <string>
#include <unordered_map>
#include <vector>

// Returns the asset if it already exists. loadShader skips loading
// the vertex/fragment shader if the path is empty. loadTexture and
// loadFont provide fallbacks on fail, whereas others invalid objects
Texture &loadTexture(const std::string &name, const std::string &path);
Font &loadFont(const std::string &name, const std::string &path);
Shader &loadShader(const std::string &name, const std::string &vertexPath, const std::string &fragmentPath);
Model &loadModel(const std::string &name, const std::string &path);
std::vector<Sound> &loadSoundIntoPool(const std::string &name, const std::string &path);

// Load all assets recursively. Creates the folder if it doesn't
// already exist. loadSounds automatically groups sounds with the
// same name in a pool but with different numbering (eg. sound,
// sound1, sound2) and loadShader automatically groups vertex (.vs)
// and (.fs) shaders.
void loadTextures(const std::string &path);
void loadFonts(const std::string &path);
void loadShaders(const std::string &path);
void loadModels(const std::string &path);
void loadSounds(const std::string &path);
void loadAssets(const std::string &path);

// Unload asset. Does nothing if it does not exist
void unloadTexture(const std::string &name);
void unloadFont(const std::string &name);
void unloadShader(const std::string &name);
void unloadModel(const std::string &name);
void unloadSound(const std::string &name);

void unloadTextures();
void unloadFonts();
void unloadShaders();
void unloadModels();
void unloadSounds();
void unloadAssets();

// Check whether asset by name exists. Assets that fail to load,
// including fallback assets, do not exist in the map and therefore
// this can be used for error checking
bool textureExists(const std::string &name);
bool fontExists(const std::string &name);
bool shaderExists(const std::string &name);
bool modelExists(const std::string &name);
bool soundExists(const std::string &name);

// Returns asset by name if it exists. getTexture and getFont provide
// fallbacks on fail, whereas others provide invalid objects.
Texture &getTexture(const std::string &name);
Font &getFont(const std::string &name);
Shader &getShader(const std::string &name);
Model &getModel(const std::string &name);
std::vector<Sound> &getSoundPool(const std::string &name);

// Get asset maps
std::unordered_map<std::string, Texture> &getTextureMap();
std::unordered_map<std::string, Font> &getFontMap();
std::unordered_map<std::string, Shader> &getShaderMap();
std::unordered_map<std::string, Model> &getModelMap();
std::unordered_map<std::string, std::vector<Sound>> &getSoundPoolMap();
