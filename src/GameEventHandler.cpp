#include "GameEventHandler.h"
#include "Hooks.h"
#include "DDNG_API.h"
#include <windows.h>
extern "C" {
bool (*PublicRegisterCPPAction)(const std::string name, const std::string description, std::function<bool(RE::Actor *)> eligibleCallback,
                                std::function<bool(RE::Actor *, std::string json_params)> executeCallback,
                                const std::string triggeringEventTypesCSV, std::string categoryStr, int priority,
                                std::string parameterSchemaJSON, std::string customCategory, std::string customParentCategory,
                                std::string tagsCSV) = nullptr;
bool (*PublicRegisterCPPSubCategory)(const std::string name, const std::string description,
                                     std::function<bool(RE::Actor *)> eligibleCallback, const std::string triggeringEventTypesCSV,
                                     int priority, std::string parameterSchemaJSON, std::string customCategory,
                                     std::string customParentCategory, std::string tagsCSV) = nullptr;
int (*PublicGetVersion)() = nullptr;
inline bool FindFunctions() {
    auto hDLL = LoadLibraryA("SkyrimNet");
    if (hDLL != nullptr) {
        PublicGetVersion = (int (*)()) GetProcAddress(hDLL, "PublicGetVersion");
        if (PublicGetVersion != nullptr && PublicGetVersion() >= 2) {
            PublicRegisterCPPAction =
                (bool (*)(const std::string name, const std::string description, std::function<bool(RE::Actor *)> eligibleCallback,
                std::function<bool(RE::Actor *, std::string json_params)> executeCallback, const std::string triggeringEventTypesCSV,
                          std::string categoryStr, int priority, std::string parameterSchemaJSON, std::string customCategory,
                          std::string customParentCategory, std::string tagsCSV)) GetProcAddress(hDLL, "PublicRegisterCPPAction");
            PublicRegisterCPPSubCategory = (bool (*)(
                const std::string name, const std::string description, std::function<bool(RE::Actor *)> eligibleCallback,
                const std::string triggeringEventTypesCSV, int priority, std::string parameterSchemaJSON, std::string customCategory,
                std::string customParentCategory, std::string tagsCSV)) GetProcAddress(hDLL, "PublicRegisterCPPSubCategory");
            return true;
        }
        
    }
    return false;
}
}
namespace plugin {
    
    
    void GameEventHandler::onLoad() {
        logger::info("onLoad()");
        Hooks::install();
    }

    void GameEventHandler::onPostLoad() {
        logger::info("onPostLoad()");
    }
    bool AlwaysEligible(RE::Actor* actor) {
        return actor && !actor->IsChild();
    }
    bool ExecuteSpank(RE::Actor *,std::string) {
        logger::info("Executed Spank Action");
        return true;
    }

    std::map<std::string, std::string> keyword_to_category;
    std::set<std::string> registered_actions;

    // ASCII letters and digits kept, whitespace becomes '_', everything else dropped.
    std::string ToActionName(std::string_view name) {
        std::string result;
        for (unsigned char c : name) {
            if (std::isalnum(c)) {
                result += static_cast<char>(c);
            } else if (std::isspace(c)) {
                result += '_';
            }
        }
        return result;
    }

    void RegisterDevice(RE::TESObjectARMO *armorInv, const std::string &category) {
        auto formId = std::format("{:08X}", armorInv->GetFormID());
        auto deviceName = ToActionName(armorInv->GetName());
        if (deviceName.empty()) {
            deviceName = formId;
        }
        auto action = std::format("EQUIP_{}_{}", category, deviceName);
        if (!registered_actions.insert(action).second) {
            action = std::format("{}_{}", action, formId);
            registered_actions.insert(action);
        }

        auto execute = std::function<bool(RE::Actor *, std::string)>([armorInv](RE::Actor *actor, std::string json) {
            if (!actor) {
                return false;
            }
            auto engine = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (!engine) {
                return false;
            }
            auto args = RE::MakeFunctionArguments(std::move(actor), RE::BSFixedString(json), static_cast<RE::TESForm *>(armorInv));
            RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback = nullptr;
            engine->DispatchStaticCall("skynet_DeviousScript", "LockDeviceOnActor", args, callback);
            return true;
        });
        auto desc = std::format("Lock a {} on a target actor", armorInv->GetName());
        PublicRegisterCPPAction(action, desc, AlwaysEligible, execute, "", "CPP_NESTED_ACTION", 15, "{\"target\": \"Actor\"}", category,
                                category, "");
    }
    void GameEventHandler::onPostPostLoad() {
        
        logger::info("onPostPostLoad()");
    }

    void GameEventHandler::onInputLoaded() {
        logger::info("onInputLoaded()");
    }

    void GameEventHandler::onDataLoaded() {
        logger::info("onDataLoaded()");
    }

    void GameEventHandler::onNewGame() {
        logger::info("onNewGame()");
    }

    void GameEventHandler::onPreLoadGame() {
        logger::info("onPreLoadGame()");
    }

    static bool patched = false;
    void GameEventHandler::onPostLoadGame() {
        if (patched == false) {
            if (DeviousDevicesAPI::LoadAPI()) {
                keyword_to_category.insert_or_assign("zad_DeviousBelt", "CHASTITY_BELTS");
                keyword_to_category.insert_or_assign("zad_DeviousBra", "CHASTITY_BRAS");
                keyword_to_category.insert_or_assign("zad_DeviousYoke", "YOKES");
                keyword_to_category.insert_or_assign("zad_DeviousPlug", "PLUGS");
                keyword_to_category.insert_or_assign("zad_DeviousCollar", "COLLARS");
                keyword_to_category.insert_or_assign("zad_DeviousArmCuffs", "ARM_CUFFS");
                keyword_to_category.insert_or_assign("zad_DeviousLegCuffs", "LEG_CUFFS");
                keyword_to_category.insert_or_assign("zad_DeviousAnkleShackles", "ANKLE_SHACKLES");
                keyword_to_category.insert_or_assign("zad_DeviousGag", "GAGS");
                keyword_to_category.insert_or_assign("zad_DeviousClamps", "PIERCINGS");
                keyword_to_category.insert_or_assign("zad_DeviousPiercingsNipple", "PIERCINGS");
                keyword_to_category.insert_or_assign("zad_DeviousArmbinder", "ARMBINDERS");
                keyword_to_category.insert_or_assign("zad_DeviousBlindfold", "BLINDFOLDS");
                keyword_to_category.insert_or_assign("zad_DeviousHarness", "HARNESSES");
                keyword_to_category.insert_or_assign("zad_DeviousPlugVaginal", "PLUGS");
                keyword_to_category.insert_or_assign("zad_DeviousPlugAnal", "PLUGS");
                keyword_to_category.insert_or_assign("zad_DeviousGagPanel", "GAGS");
                keyword_to_category.insert_or_assign("zad_DeviousPiercingsVaginal", "PIERCINGS");
                keyword_to_category.insert_or_assign("zad_DeviousCorset", "CORSETS");
                keyword_to_category.insert_or_assign("zad_DeviousBoots", "BOOTS");
                keyword_to_category.insert_or_assign("zad_DeviousGloves", "GLOVES");
                keyword_to_category.insert_or_assign("zad_DeviousHood", "HOODS");
                keyword_to_category.insert_or_assign("zad_DeviousSuit", "SUITS");
                keyword_to_category.insert_or_assign("zad_DeviousButterfly", "BUTTERFLY_BINDERS");
                keyword_to_category.insert_or_assign("zad_DeviousArmbinderElbow", "ELBOW_BINDERS");
                keyword_to_category.insert_or_assign("zad_DeviousStraitJacket", "STRAITJACKETS");
                if (FindFunctions()) {
                    PublicRegisterCPPSubCategory("BDSMLOCK", "Lock a gag, collar, chastity belt, or other BDSM device on a target", AlwaysEligible, "", 1, "",
                                                 "BDSMLOCK", "", "");
                    PublicRegisterCPPSubCategory("ANKLE_SHACKLES", "Pick the ankle shackles to lock on a target", AlwaysEligible, "", 1,
                                                 "", "ANKLE_SHACKLES", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("ARMBINDERS", "Pick the arm binder to lock on a target", AlwaysEligible, "", 1,
                                                 "", "ARMBINDERS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("ARM_CUFFS", "Pick the arm cuff to lock on a target", AlwaysEligible, "", 1, "",
                                                 "ARM_CUFFS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("CHASTITY_BELTS", "Pick the chastity belt to lock on a target", AlwaysEligible, "", 1,
                                                 "", "CHASTITY_BELTS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("CHASTITY_BRAS", "Pick the chastity bra to lock on a target", AlwaysEligible, "", 1,
                                                 "", "CHASTITY_BRAS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("BLINDFOLDS", "Pick the blindfold to lock on a target", AlwaysEligible, "", 1,
                                                 "", "BLINDFOLDS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("BOOTS", "Pick the boot to lock on a target", AlwaysEligible, "", 1, "", "BOOTS",
                                                 "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("BUTTERFLY_BINDERS", "Pick the butterfly binder to lock on a target", AlwaysEligible, "",
                                                 1, "", "BUTTERFLY_BINDERS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("COLLARS", "Pick the collar to lock on a target", AlwaysEligible, "", 1, "",
                                                 "COLLARS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("CORSETS", "Pick the corset to lock on a target", AlwaysEligible, "", 1, "",
                                                 "CORSETS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("ELBOW_BINDERS", "Pick the elbow binder to lock on a target", AlwaysEligible, "", 1,
                                                 "", "ELBOW_BINDERS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("GAGS", "Pick the gag to lock on a target", AlwaysEligible, "", 1, "", "GAGS",
                                                 "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("GLOVES", "Pick the glove to lock on a target", AlwaysEligible, "", 1, "",
                                                 "GLOVES", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("HARNESSES", "Pick the harness to lock on a target", AlwaysEligible, "", 1, "",
                                                 "HARNESSES", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("HOODS", "Pick the hood to lock on a target", AlwaysEligible, "", 1, "", "HOODS",
                                                 "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("LEG_CUFFS", "Pick the leg cuffs to lock on a target", AlwaysEligible, "", 1, "",
                                                 "LEG_CUFFS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("PIERCINGS", "Pick the piercing to lock on a target", AlwaysEligible, "", 1, "",
                                                 "PIERCINGS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("PLUGS", "Pick the plug to lock on a target", AlwaysEligible, "", 1, "", "PLUGS",
                                                 "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("SUITS", "Pick the suit to lock on a target", AlwaysEligible, "", 1, "", "SUITS",
                                                 "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("STRAITJACKETS", "Pick the straitjacket to lock on a target", AlwaysEligible, "", 1,
                                                 "", "STRAITJACKETS", "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("YOKES", "Pick the yoke to lock on a target", AlwaysEligible, "", 1, "", "YOKES",
                                                 "BDSMLOCK", "");
                    PublicRegisterCPPSubCategory("OTHER", "Pick a device outside any of the other categories to lock on a target", AlwaysEligible, "", 1, "",
                                                 "OTHER", "BDSMLOCK", "");

                    //if (auto DDE = RE::TESDataHandler::GetSingleton()->LookupLoadedModByName("Devious Devices - Expansion.esm")) {
                    for (auto armorInv: RE::TESDataHandler::GetSingleton()->GetFormArray<RE::TESObjectARMO>()) {
                        if (!armorInv || !armorInv->HasKeywordString("zad_InventoryDevice")) {
                            continue;
                        }
                        auto armor = DeviousDevicesAPI::g_API->GetDeviceRender(armorInv);
                        if (!armor) {
                            continue;
                        }
                        std::set<std::string> categories;
                        for (auto &[keyword, category]: keyword_to_category) {
                            if (armor->HasKeywordString(keyword) || armorInv->HasKeywordString(keyword)) {
                                categories.insert(category);
                            }
                        }
                        if (categories.empty()) {
                            categories.insert("OTHER");
                        }
                        for (auto &category: categories) {
                            RegisterDevice(armorInv, category);
                        }
                    }

                    //}
                    logger::info("Found SkyrimNet API");
                }
            }
        }
        patched = true;
        logger::info("onPostLoadGame()");
    }
    void GameEventHandler::onSaveGame() {
        logger::info("onSaveGame()");
    }

    void GameEventHandler::onDeleteGame() {
        logger::info("onDeleteGame()");
    }
}  // namespace plugin