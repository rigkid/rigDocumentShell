#include "rigDocumentShell.h"

#include "core/IMui.h"
#include "core/pack/PackRegistry.h"
#include "core/RigKitEngine.h"
#include "MWindow.h"
#include "SkippedKeysWindow.h"
#include "rigImGui.h"

#include <memory>
#include <spdlog/spdlog.h>

namespace rigkit {

rigDocumentShell::rigDocumentShell() : IPack("rigDocumentShell") {}

bool rigDocumentShell::init() {
	spdlog::info("[rigDocumentShell] init");
	return true;
}

void rigDocumentShell::setup() {
	ensureSkippedKeys();
}

void rigDocumentShell::onUiAttached() {
	ensureSkippedKeys();
}

void rigDocumentShell::ensureSkippedKeys() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	// Edit Mode is host-owned (Viewer calls enableEditMode; Player does not).
	if (!engine->getUiManager()) {
		spdlog::warn("[rigDocumentShell] no IMui - chrome skipped (need rigImGui)");
		return;
	}
	auto* mui = rigImGui::mui(engine);
	auto* wm = mui ? mui->getWindowManager() : nullptr;
	if (!wm || wm->getWindow<SkippedKeysWindow>("Skipped keys")) {
		return;
	}
	wm->createWindow<SkippedKeysWindow>(&m_shell);
	wm->hideWindow("Skipped keys");
	spdlog::info("[rigDocumentShell] Skipped keys window registered");
}

} // namespace rigkit

namespace {
struct rigDocumentShellRegistrar {
	rigDocumentShellRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigDocumentShell", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigDocumentShell>());
		});
	}
};
static rigDocumentShellRegistrar rigDocumentShell_auto_reg;
} // namespace
