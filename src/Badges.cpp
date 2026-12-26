#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/CommentCell.hpp>

#include "Cache.hpp"
#include "Includes.hpp"

using namespace geode::prelude;

#include <dasshu.badgified/Badgified.hpp>

static bool isEditor(int accountID) {
    for (const auto& editor : Cache::getEditorsList()) {
        if (editor.accountID == accountID) {
            return true;
        }
    }
    return false;
}

static std::optional<Role> getRole(int accountID) {
    for (const auto& editor : Cache::getEditorsList()) {
        if (editor.accountID == accountID) {
            return editor.role;
        }
    }
    return std::nullopt;
}

$on_mod(Loaded) {
    dasshu::badgified::registerBadge(
        "challenge-progression-moderator"_spr,
        "GD Challenge Progression Moderartor",
        "GD Challenge Progression list moderators!\n\n<cr>one of them really likes Congregation...</c>",
        [] (const dasshu::badgified::Badge& badge) {
            if (!badge.user) return;
            const int accountID = badge.user->m_accountID;
            if (!isEditor(accountID)) return;

            CCSprite* helper = CCSprite::createWithSpriteFrameName("GDCP_moderator.png"_spr);
            helper->setTag(4);

            auto role = getRole(accountID);
            if (!role.has_value() || role.value() != Role::Helper) return;

            dasshu::badgified::showBadge(badge, helper);
        }
    );
    dasshu::badgified::registerBadge(
        "challenge-progression-developer"_spr,
        "GD Challenge Progression Developer",
        "Developer of the list or the <cg>GD Challenge Progression Geode mod</c>!\n\n<cr>these ones pull the strings...</c>",
        [] (const dasshu::badgified::Badge& badge) {
            if (!badge.user) return;
            const int accountID = badge.user->m_accountID;
            if (!isEditor(accountID)) return;

            CCSprite* developer = CCSprite::createWithSpriteFrameName("GDCP_developer.png"_spr);
            developer->setTag(3);

            auto role = getRole(accountID);
            if (!role.has_value() || role.value() != Role::Dev) return;

            dasshu::badgified::showBadge(badge, developer);
        }
    );
    dasshu::badgified::registerBadge(
        "challenge-progression-co-owner"_spr,
        "GD Challenge Progression Co-owner",
        "Co-Owner of the GD Challenge Progression list!\n\n<cr>sadcraft, suck an egg already...</c>",
        [] (const dasshu::badgified::Badge& badge) {
            if (!badge.user) return;
            const int accountID = badge.user->m_accountID;
            if (!isEditor(accountID)) return;

            CCSprite* coOwner = CCSprite::createWithSpriteFrameName("GDCP_coOwner.png"_spr);
            coOwner->setTag(2);

            auto role = getRole(accountID);
            if (!role.has_value() || role.value() != Role::Admin) return;

            dasshu::badgified::showBadge(badge, coOwner);
        }
    );
    dasshu::badgified::registerBadge(
        "challenge-progression-owner"_spr,
        "GD Challenge Progression Owner",
        "The owner of the GD Challenge Progression list!\n\n<cr>there's only one of these...</c>",
        [] (const dasshu::badgified::Badge& badge) {
            if (!badge.user) return;
            const int accountID = badge.user->m_accountID;
            if (!isEditor(accountID)) return;

            CCSprite* owner = CCSprite::createWithSpriteFrameName("GDCP_owner.png"_spr);
            owner->setTag(1);

            auto role = getRole(accountID);
            if (!role.has_value() || role.value() != Role::Owner) return;

            dasshu::badgified::showBadge(badge, owner);
        }
    );
}