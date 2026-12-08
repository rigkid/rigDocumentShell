#include "DocumentShell.h"

#include <spdlog/spdlog.h>
#include "core/IMui.h"
#include "core/RigKitEngine.h"
#include "rigGui.h"

namespace rigkit {

void DocumentShell::attachChrome(IMui& ui, bool editModeOn, bool dockPassthroughCentral) {
	ui.setDockPassthroughCentral(dockPassthroughCentral);
	auto* engine = ui.getRigKitEngine();
	m_shell = engine ? guiShell(*engine) : nullptr;
	if (!m_shell) {
		spdlog::warn("[rigDocumentShell] attachChrome: no GuiShell bound to engine");
		return;
	}
	if (editModeOn && engine->editModeEnabled()) {
		m_shell->setEditMode(true);
	}
	m_shell->commands().registerFileAction("Open...", [this]() { promptOpen(); }, "Ctrl+O");
}

void DocumentShell::promptOpen() {
	if (!m_shell) {
		spdlog::warn("[rigDocumentShell] promptOpen: attachChrome first");
		return;
	}
	m_shell->openFileDialog("Open Rig document", m_filters, [this](const std::string& path) {
		if (path.empty() || !m_onOpen) {
			return;
		}
		m_shell->commands().noteRecentFile(path);
		m_onOpen(path);
	});
}

void DocumentShell::notifyNeedsPlayer() {
	spdlog::info("[rigDocumentShell] Document has a play loop - Viewer presents; Player plays. "
				 "Open the .rig in RigPlayer.");
	if (m_onNeedsPlayer) {
		m_onNeedsPlayer();
	}
}

bool DocumentShell::needsPlayer(const std::vector<std::string>& skippedKeys, bool hasLuaCode) {
	if (hasLuaCode) {
		return true;
	}
	for (const auto& key : skippedKeys) {
		if (key.rfind("rig.pixel.", 0) == 0 || key.rfind("rig.music.", 0) == 0 ||
			key.rfind("rig.input.", 0) == 0 || key.rfind("rig.media.code", 0) == 0) {
			return true;
		}
	}
	return false;
}

} // namespace rigkit
