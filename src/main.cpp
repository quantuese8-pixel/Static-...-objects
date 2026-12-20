#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <eclipse/eclipse.hpp>

using namespace geode::prelude;

namespace {
    constexpr auto ID_DETAILS = "editor-select-only-details";
    constexpr auto ID_STATIC  = "editor-select-only-static";

    // Details = pure decoration objects.
    bool isDetail(GameObject* obj) {
        return obj->m_objectType == GameObjectType::Decoration;
    }

    // Static = everything that is not a decoration and not a trigger.
    // (If you want a different definition, change only these two functions.)
    bool isStatic(GameObject* obj) {
        return !isDetail(obj) && !obj->m_isTrigger;
    }

    // Returns true if the object is allowed to be selected right now.
    bool passesFilter(GameObject* obj) {
        if (!obj) return false;
        if (eclipse::config::get<bool>(ID_DETAILS, false)) return isDetail(obj);
        if (eclipse::config::get<bool>(ID_STATIC, false))  return isStatic(obj);
        return true;
    }

    bool filterActive() {
        return eclipse::config::get<bool>(ID_DETAILS, false)
            || eclipse::config::get<bool>(ID_STATIC, false);
    }
}

$on_mod(Loaded) {
    auto tab = eclipse::MenuTab::find("Select Filter");

    tab.addToggle(ID_DETAILS, "Select only Details", [](bool on) {
        // the two modes are mutually exclusive
        if (on) eclipse::config::set<bool>(ID_STATIC, false);
    }).setDescription("In the editor, only Details (decoration) objects can be selected.");

    tab.addToggle(ID_STATIC, "Select only Static", [](bool on) {
        if (on) eclipse::config::set<bool>(ID_DETAILS, false);
    }).setDescription("In the editor, only Static objects (blocks, hazards, portals, etc., without triggers) can be selected.");
}

class $modify(SelectFilterUI, EditorUI) {
    // drag-select, select all, select by group, etc.
    void selectObjects(CCArray* objects, bool ignoreFilter) {
        if (!objects || !filterActive()) {
            return EditorUI::selectObjects(objects, ignoreFilter);
        }

        auto filtered = CCArray::create();
        for (auto obj : CCArrayExt<GameObject*>(objects)) {
            if (passesFilter(obj)) filtered->addObject(obj);
        }
        EditorUI::selectObjects(filtered, ignoreFilter);
    }

    // single tap on an object
    void selectObject(GameObject* obj, bool filter) {
        if (filterActive() && !passesFilter(obj)) return;
        EditorUI::selectObject(obj, filter);
    }
};
