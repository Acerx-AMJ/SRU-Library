#include "SRU/assets.hpp"
#include "SRU/error.hpp"
#include <filesystem>

static std::unordered_map<std::string, Texture> textures;
static std::unordered_map<std::string, Font> fonts;
static std::unordered_map<std::string, Shader> shaders;
static std::unordered_map<std::string, Model> models;
static std::unordered_map<std::string, std::vector<Sound>> sounds;

static Texture fallbackTexture {0};
static Font fallbackFont = GetFontDefault();
static Shader fallbackShader {0};
static Model fallbackModel {{}, 0};
static std::vector<Sound> fallbackSound;

// Load asset functions
Texture &loadTexture(const std::string &name, const std::string &path) {
   if (auto it = textures.find(name); it != textures.end()) {
      return it->second;
   }

   Texture texture = LoadTexture(path.c_str());
   if (!IsTextureValid(texture)) {
      if (!IsTextureValid(fallbackTexture)) {
         Image image = GenImageChecked(8, 8, 2, 2, BLACK, PURPLE);
         fallbackTexture = LoadTextureFromImage(image);
         UnloadImage(image);
      }
      SRULibWarning("srulib::loadTexture: Failed to load texture from file '%s'. Using fallback.\n", path.c_str());
      return fallbackTexture;
   }

   textures.insert({name, texture});
   return textures[name];
}

Font &loadFont(const std::string &name, const std::string &path) {
   if (auto it = fonts.find(name); it != fonts.end()) {
      return it->second;
   }

   Font font = LoadFontEx(path.c_str(), 120, nullptr, 0);
   if (!IsFontValid(font)) {
      SRULibWarning("srulib::loadFont: Failed to load font from file '%s'. Using fallback.\n", path.c_str());
      return fallbackFont;
   }

   SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
   fonts.insert({name, font});
   return fonts[name];
}

Shader &loadShader(const std::string &name, const std::string &vertexPath, const std::string &fragmentPath) {
   if (auto it = shaders.find(name); it != shaders.end()) {
      return it->second;
   }

   Shader shader = LoadShader((vertexPath.empty() ? nullptr : vertexPath.c_str()), (fragmentPath.empty() ? nullptr : fragmentPath.c_str()));
   if (!IsShaderValid(shader)) {
      SRULibWarning("srulib::loadShader: Failed to load shader from files: vertex: '%s', fragment: '%s'.\n", vertexPath.c_str(), fragmentPath.c_str());
      return fallbackShader;
   }

   shaders.insert({name, shader});
   return shaders[name];
}

Model &loadModel(const std::string &name, const std::string &path) {
   if (auto it = models.find(name); it != models.end()) {
      return it->second;
   }

   Model model = LoadModel(path.c_str());
   if (!IsModelValid(model)) {
      SRULibWarning("srulib::loadModel: Failed to load model from file '%s'.\n", path.c_str());
      return fallbackModel;
   }

   models.insert({name, model});
   return models[name];
}

std::vector<Sound> &loadSoundIntoPool(const std::string &name, const std::string &path) {
   Sound newSound = LoadSound(path.c_str());
   if (!IsSoundValid(newSound)) {
      SRULibWarning("srulib::loadSoundIntoPool: Failed to load sound from file '%s'.\n", path.c_str());
      return fallbackSound;
   }

   std::vector<Sound> &pool = sounds[name];
   pool.push_back(newSound);
   return pool;
}

void loadTextures(const std::string &path) {
   if (std::filesystem::exists(path) && !std::filesystem::is_directory(path)) {
      SRULibWarning("srulib::loadTextures: Path '%s' is not a directory.\n", path.c_str());
      return;
   }
   
   std::filesystem::create_directories(path);
   for (const auto &file: std::filesystem::recursive_directory_iterator(path)) {
      if (file.is_regular_file()) {
         loadTexture(file.path().stem().string(), file.path().string());
      }
   }
}

void loadFonts(const std::string &path) {
   if (std::filesystem::exists(path) && !std::filesystem::is_directory(path)) {
      SRULibWarning("srulib::loadFonts: Path '%s' is not a directory.\n", path.c_str());
      return;
   }
   
   std::filesystem::create_directories(path);
   for (const auto &file: std::filesystem::recursive_directory_iterator(path)) {
      if (file.is_regular_file()) {
         loadFont(file.path().stem().string(), file.path().string());
      }
   }
}

void loadShaders(const std::string &path) {
   if (std::filesystem::exists(path) && !std::filesystem::is_directory(path)) {
      SRULibWarning("srulib::loadShaders: Path '%s' is not a directory.\n", path.c_str());
      return;
   }

   std::filesystem::create_directories(path);
   for (const auto &file: std::filesystem::recursive_directory_iterator(path)) {
      if (!file.is_regular_file()) {
         continue;
      }
      
      std::string filename = file.path().stem().string();

      if (shaders.find(filename) != shaders.end()) {
         continue;
      }

      if (file.path().extension().string() == ".fs") {
         std::filesystem::path vertexPath = file.path().parent_path() / (filename + ".vs");
         loadShader(filename, (std::filesystem::exists(vertexPath) ? vertexPath.string() : std::string()), file.path().string());
      } else if (file.path().extension().string() == ".vs") {
         std::filesystem::path fragmentPath = file.path().parent_path() / (filename + ".fs");
         loadShader(filename, file.path().string(), (std::filesystem::exists(fragmentPath) ? fragmentPath.string() : std::string()));
      }
   }
}

void loadModels(const std::string &path) {
   if (std::filesystem::exists(path) && !std::filesystem::is_directory(path)) {
      SRULibWarning("srulib::loadModels: Path '%s' is not a directory.\n", path.c_str());
      return;
   }
   
   std::filesystem::create_directories(path);
   for (const auto &file: std::filesystem::recursive_directory_iterator(path)) {
      if (file.is_regular_file()) {
         loadModel(file.path().stem().string(), file.path().string());
      }
   }
}

void loadSounds(const std::string &path) {
   if (std::filesystem::exists(path) && !std::filesystem::is_directory(path)) {
      SRULibWarning("srulib::loadSounds: Path '%s' is not a directory.\n", path.c_str());
      return;
   }

   std::filesystem::create_directories(path);
   for (const auto &file: std::filesystem::recursive_directory_iterator(path)) {
      if (!file.is_regular_file()) {
         continue;
      }

      std::string stem = file.path().stem().string();
      if (!stem.empty() && isdigit(stem.back())) {
         size_t pos = stem.find_last_not_of("1234567890");
         if (pos != std::string::npos) stem = stem.substr(0, pos + 1);
      }
      loadSoundIntoPool(stem, file.path().string());
   }
}

void loadAssets(const std::string &path) {
   enum FileType: char {
      FILETYPE_TEXTURE,
      FILETYPE_FONT,
      FILETYPE_SHADER,
      FILETYPE_MODEL,
      FILETYPE_SOUND
   };

   static std::unordered_map<std::string, FileType> fileTypeExtensions {{
      // Supported textures by Raylib
      {".png", FILETYPE_TEXTURE}, {".bmp", FILETYPE_TEXTURE}, {".tga", FILETYPE_TEXTURE}, {".jpg", FILETYPE_TEXTURE},
      {".jpeg", FILETYPE_TEXTURE}, {".gif", FILETYPE_TEXTURE}, {".qoi", FILETYPE_TEXTURE}, {".psd", FILETYPE_TEXTURE},
      {".dds", FILETYPE_TEXTURE}, {".hdr", FILETYPE_TEXTURE}, {".ktx", FILETYPE_TEXTURE}, {".astc", FILETYPE_TEXTURE},
      {".pkm", FILETYPE_TEXTURE}, {".pvr", FILETYPE_TEXTURE},

      // Supported fonts by Raylib
      {".fnt", FILETYPE_FONT}, {".ttf", FILETYPE_FONT}, {".otf", FILETYPE_FONT},

      // Shaders
      {".fs", FILETYPE_SHADER}, {".vs", FILETYPE_SHADER},

      // Supported models by Raylib
      {".obj", FILETYPE_MODEL}, {".iqm", FILETYPE_MODEL}, {".gltf", FILETYPE_MODEL}, {".vox", FILETYPE_MODEL}, {".m3d", FILETYPE_MODEL},

      // Supported audio by Raylib
      {".wav", FILETYPE_SOUND}, {".ogg", FILETYPE_SOUND}, {".mp3", FILETYPE_SOUND}, {".flac", FILETYPE_SOUND}, {".xm", FILETYPE_SOUND},
      {".mod", FILETYPE_SOUND}, {".qoa", FILETYPE_SOUND}
   }};

   if (std::filesystem::exists(path) && !std::filesystem::is_directory(path)) {
      SRULibWarning("srulib::loadAssets: Path '%s' is not a directory.\n", path.c_str());
      return;
   }

   std::filesystem::create_directories(path);
   for (const auto &file: std::filesystem::recursive_directory_iterator(path)) {
      if (!file.is_regular_file()) {
         continue;
      }

      if (auto it = fileTypeExtensions.find(file.path().extension().string()); it != fileTypeExtensions.end()) {
         FileType type = it->second;

         switch (type) {
         case FILETYPE_TEXTURE:
            loadTexture(file.path().stem().string(), file.path().string());
            break;
         case FILETYPE_FONT:
            loadFont(file.path().stem().string(), file.path().string());
            break;
         case FILETYPE_SHADER: {
            std::string filename = file.path().stem().string();

            if (shaders.find(filename) != shaders.end()) {
               continue;
            }

            if (file.path().extension().string() == ".fs") {
               std::filesystem::path vertexPath = file.path().parent_path() / (filename + ".vs");
               loadShader(filename, (std::filesystem::exists(vertexPath) ? vertexPath.string() : std::string()), file.path().string());
            } else if (file.path().extension().string() == ".vs") {
               std::filesystem::path fragmentPath = file.path().parent_path() / (filename + ".fs");
               loadShader(filename, file.path().string(), (std::filesystem::exists(fragmentPath) ? fragmentPath.string() : std::string()));
            }
            break;
         }
         case FILETYPE_MODEL:
            loadModel(file.path().stem().string(), file.path().string());
            break;
         case FILETYPE_SOUND: {
            std::string stem = file.path().stem().string();
            if (!stem.empty() && isdigit(stem.back())) {
               size_t pos = stem.find_last_not_of("1234567890");
               if (pos != std::string::npos) stem = stem.substr(0, pos + 1);
            }
            loadSoundIntoPool(stem, file.path().string());
            break;
         }}
      }
   }
}

// Unload asset functions
void unloadTexture(const std::string &name) {
   if (auto it = textures.find(name); it != textures.end()) {
      UnloadTexture(it->second);
      textures.erase(it);
   }
}

void unloadFont(const std::string &name) {
   if (auto it = fonts.find(name); it != fonts.end()) {
      UnloadFont(it->second);
      fonts.erase(it);
   }
}

void unloadShader(const std::string &name) {
   if (auto it = shaders.find(name); it != shaders.end()) {
      UnloadShader(it->second);
      shaders.erase(it);
   }
}

void unloadModel(const std::string &name) {
   if (auto it = models.find(name); it != models.end()) {
      UnloadModel(it->second);
      models.erase(it);
   }
}

void unloadSound(const std::string &name) {
   if (auto it = sounds.find(name); it != sounds.end()) {
      for (Sound &sound: it->second) {
         UnloadSound(sound);
      }
      sounds.erase(it);
   }
}

void unloadTextures() {
   for (auto &[_, texture]: textures) {
      UnloadTexture(texture);
   }
   if (IsTextureValid(fallbackTexture)) {
      UnloadTexture(fallbackTexture);
      fallbackTexture = {0};
   }
   textures.clear();
}

void unloadFonts() {
   for (auto &[_, font]: fonts) {
      UnloadFont(font);
   }
   fonts.clear();
}

void unloadShaders() {
   for (auto &[_, shader]: shaders) {
      UnloadShader(shader);
   }
   shaders.clear();
}

void unloadModels() {
   for (auto &[_, model]: models) {
      UnloadModel(model);
   }
   models.clear();
}

void unloadSounds() {
   for (auto &[_, soundPool]: sounds) {
      for (Sound &sound: soundPool) {
         UnloadSound(sound);
      }
   }
   sounds.clear();
}

void unloadAssets() {
   unloadTextures();
   unloadFonts();
   unloadShaders();
   unloadModels();
   unloadSounds();
}

// Asset getter functions
bool textureExists(const std::string &name) {
   return textures.find(name) != textures.end();
}

bool fontExists(const std::string &name) {
   return fonts.find(name) != fonts.end();
}

bool shaderExists(const std::string &name) {
   return shaders.find(name) != shaders.end();
}

bool modelExists(const std::string &name) {
   return models.find(name) != models.end();
}

bool soundExists(const std::string &name) {
   return sounds.find(name) != sounds.end();
}

Texture &getTexture(const std::string &name) {
   if (auto it = textures.find(name); it != textures.end()) {
      return it->second;
   }

   if (!IsTextureValid(fallbackTexture)) {
      Image image = GenImageChecked(8, 8, 2, 2, BLACK, PURPLE);
      fallbackTexture = LoadTextureFromImage(image);
      UnloadImage(image);
   }
   SRULibWarning("srulib::getTexture: Texture '%s' does not exist. Using fallback.\n", name.c_str());
   return fallbackTexture;
}

Font &getFont(const std::string &name) {
   if (auto it = fonts.find(name); it != fonts.end()) {
      return it->second;
   }
   SRULibWarning("srulib::getFont: Font '%s' does not exist. Using fallback.\n", name.c_str());
   return fallbackFont;
}

Shader &getShader(const std::string &name) {
   if (auto it = shaders.find(name); it != shaders.end()) {
      return it->second;
   }
   SRULibWarning("srulib::getShader: Shader '%s' does not exist.\n", name.c_str());
   return fallbackShader;
}

Model &getModel(const std::string &name) {
   if (auto it = models.find(name); it != models.end()) {
      return it->second;
   }
   SRULibWarning("srulib::getModel: Model '%s' does not exist.\n", name.c_str());
   return fallbackModel;
}

std::vector<Sound> &getSoundPool(const std::string &name) {
   if (auto it = sounds.find(name); it != sounds.end()) {
      return it->second;
   }
   SRULibWarning("srulib::getSoundPool: Sound '%s' does not exist.\n", name.c_str());
   return fallbackSound;
}

std::unordered_map<std::string, Texture> &getTextureMap() {
   return textures;
}

std::unordered_map<std::string, Font> &getFontMap() {
   return fonts;
}

std::unordered_map<std::string, Shader> &getShaderMap() {
   return shaders;
}

std::unordered_map<std::string, Model> &getModelMap() {
   return models;
}

std::unordered_map<std::string, std::vector<Sound>> &getSoundPoolMap() {
   return sounds;
}
