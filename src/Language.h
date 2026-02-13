#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <string>
#include <map>
#include <vector>

class Language {
public:
    static Language& getInstance();
    
    void loadLanguage(const std::string& langCode);
    void cycleLanguage();
    std::string get(const std::string& key) const;
    std::string getWeaponName(const std::string& weaponId) const;
    std::string getAttachmentName(const std::string& type, const std::string& id) const;
    
    std::string getCurrentLanguage() const { return currentLanguage; }
    std::vector<std::pair<std::string, std::string>> getAvailableLanguages() const;
    
private:
    Language() = default;
    Language(const Language&) = delete;
    Language& operator=(const Language&) = delete;
    
    std::map<std::string, std::string> strings;
    std::string currentLanguage;
    
    void loadFromJson(const std::string& langCode);
};

#endif
