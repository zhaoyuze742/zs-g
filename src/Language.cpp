#include "Language.h"
#include <mutex>
#include <fstream>
#include <sstream>
#include <functional>

Language& Language::getInstance() {
    static Language instance;
    return instance;
}

void Language::loadLanguage(const std::string& langCode) {
    currentLanguage = langCode;
    strings.clear();
    // Load from JSON file and flatten into key->value map
    loadFromJson(langCode);
}

void Language::cycleLanguage() {
    // Cycle through available languages and reload
    auto langs = getAvailableLanguages();
    size_t idx = 0;
    for (size_t i = 0; i < langs.size(); ++i) {
        if (langs[i].first == currentLanguage) { idx = i; break; }
        idx = i;
    }
    idx = (idx + 1) % langs.size();
    loadLanguage(langs[idx].first);
}

std::string Language::get(const std::string& key) const {
    auto it = strings.find(key);
    if (it != strings.end()) return it->second;
    return key; // fallback to key
}

std::string Language::getWeaponName(const std::string& weaponId) const {
    // Stub: map common ids to English names; in a full implementation, localize
    if (weaponId == "ak47") return "AK-47";
    if (weaponId == "m4a4") return "M4A4";
    if (weaponId == "awp") return "AWP";
    return weaponId;
}

std::string Language::getAttachmentName(const std::string& type, const std::string& id) const {
    // Stub: return id for now
    return id;
}

std::vector<std::pair<std::string, std::string>> Language::getAvailableLanguages() const {
    return {
        {"zh-CN", "简体中文"},
        {"zh-TW", "繁體中文"},
        {"en", "English"},
        {"ja", "日本語"},
        {"ko", "한국어"}
    };
}

void Language::loadFromJson(const std::string& langCode) {
    // Load JSON from lang/<langCode>.json and flatten into dot-notated keys
    std::string path = "lang/" + langCode + ".json";
    std::ifstream in(path);
    if (!in) {
        // Fallback to english if file not found
        path = "lang/en.json";
        in.open(path);
        if (!in) return;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    std::string content = buffer.str();
    in.close();

    // Simple recursive descent parser for a subset of JSON (objects with string values and nested objects)
    size_t i = 0;
    std::function<void(const std::string&)> parseObject;
    std::function<void(const std::string&, const std::string&)> addPair;
    std::map<std::string, std::string> local;

    auto skipWs = [&](void){ while (i < content.size() && isspace(static_cast<unsigned char>(content[i]))) ++i; };
    auto parseString = [&]()->std::string {
        // assumes current char is '"'
        std::string s;
        ++i; // skip opening quote
        while (i < content.size()) {
            char c = content[i++];
            if (c == '\\') {
                if (i < content.size()) {
                    char nxt = content[i++];
                    if (nxt == 'n') s.push_back('\n');
                    else if (nxt == 't') s.push_back('\t');
                    else s.push_back(nxt);
                }
            } else if (c == '"') {
                break;
            } else {
                s.push_back(c);
            }
        }
        return s;
    };

    addPair = [&](const std::string& base, const std::string& key){
        // nothing
    };

    parseObject = [&](const std::string& base){
        skipWs();
        if (i >= content.size() || content[i] != '{') return;
        ++i; // '{'
        while (true) {
            skipWs();
            if (i >= content.size()) break;
            if (content[i] == '}') { ++i; break; }
            // key
            if (content[i] == '"') {
                std::string key = parseString();
                skipWs();
                if (i < content.size() && content[i] == ':') {
                    ++i;
                    skipWs();
                    // value can be string or object
                    if (i < content.size() && content[i] == '"') {
                        std::string value = parseString();
                        std::string fullKey = base.empty() ? key : base + "." + key;
                        strings[fullKey] = value;
                    } else if (content[i] == '{') {
                        std::string newBase = base.empty() ? key : base + "." + key;
                        parseObject(newBase);
                    } else {
                        // other primitive types not expected; skip
                    }
                    skipWs();
                    if (i < content.size() && content[i] == ',') { ++i; continue; }
                }
            } else {
                // Unexpected token, skip
                ++i;
            }
        }
    };

    // Start parsing with empty base
    i = 0;
    parseObject("");
}
