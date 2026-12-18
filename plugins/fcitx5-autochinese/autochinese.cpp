#include <fcitx/addonfactory.h>
#include <fcitx/addoninstance.h>
#include <fcitx/addonmanager.h>
#include <fcitx/instance.h>
#include <fcitx-utils/dbus/bus.h>
#include <fcitx-utils/dbus/message.h>
#include <fcitx-utils/log.h>

using namespace fcitx;

class AutoChinese final : public AddonInstance {
    std::unique_ptr<HandlerTableEntry<EventHandler>> hook_;
public:
    explicit AutoChinese(Instance *instance) {
        hook_ = instance->watchEvent(EventType::InputContextSwitchInputMethod,
            EventWatcherPhase::PostInputMethod, [instance](Event &event) {
                auto &change = static_cast<InputContextSwitchInputMethodEvent &>(event);
                if (change.oldInputMethod() == "rime" ||
                    instance->inputMethod(change.inputContext()) != "rime") {
                    return;
                }
                // Activation completes in ReservedLast. Never block on our own process.
                try {
                    dbus::Bus bus(dbus::BusType::Session);
                    auto call = bus.createMethodCall("org.fcitx.Fcitx5", "/rime",
                        "org.fcitx.Fcitx.Rime1", "SetAsciiMode");
                    call << false;
                    if (!call.send()) {
                        FCITX_WARN() << "Failed to send SetAsciiMode";
                    }
                    bus.flush();
                } catch (const std::exception &e) {
                    FCITX_WARN() << e.what();
                }
            });
    }
};

class AutoChineseFactory final : public AddonFactory {
public:
    AddonInstance *create(AddonManager *manager) override {
        return new AutoChinese(manager->instance());
    }
};
FCITX_ADDON_FACTORY(AutoChineseFactory)
