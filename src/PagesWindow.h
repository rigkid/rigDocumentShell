#pragma once

/**
 * @brief Pages panel - include and `createWindow<rigkit::PagesWindow>()`.
 * @details Lives on **rigDocumentShell**. Needs **rigImGui** (`ImGuiPanel`) and
 * **rigProject** (`CPage` / `rig/pages.h`). View options call `setPageLayout` /
 * `focusPage` / `fitPages`.
 */

#include <cstdio>
#include <imgui.h>

#include "core/RigKitEngine.h"
#include "ecs/MEcs.h"
#include "CPage.h"
#include "ImGuiPanel.h"
#include "rig/pages.h"

namespace rigkit {

class PagesWindow : public rigkit::ImGuiPanel {
  public:
	PagesWindow() : rigkit::ImGuiPanel("Pages", 0) { setCategory("Project"); }

  protected:
	void renderContents() override {
		const int n = rig::pageCount();
		if (n <= 0) {
			ImGui::TextDisabled("No pages. Call makePage.");
			return;
		}

		int mode = 0;
		if (rig::pageLayout() == rig::PageLayout::Single) {
			mode = 1;
		} else if (rig::pageLayout() == rig::PageLayout::Spread) {
			mode = 2;
		}
		if (ImGui::RadioButton("Scroll", mode == 0)) {
			rig::setPageLayout(rig::PageLayout::Stack);
		}
		ImGui::SameLine();
		if (ImGui::RadioButton("One page", mode == 1)) {
			rig::setPageLayout(rig::PageLayout::Single);
		}
		ImGui::SameLine();
		if (ImGui::RadioButton("Spreads", mode == 2)) {
			rig::setPageLayout(rig::PageLayout::Spread);
		}

		ImGui::Text("Page %d / %d   %.0f%%", rig::activePageIndex() + 1, n, rig::pageZoom() * 100.f);
		if (ImGui::Button("<")) {
			const int cur = rig::activePageIndex();
			if (rig::pageLayout() == rig::PageLayout::Spread) {
				if (cur <= 0) {
					rig::focusPage(0);
				} else if (cur == 1) {
					rig::focusPage(0);
				} else {
					rig::focusPage(cur - 2);
				}
			} else {
				rig::focusPage(cur - 1);
			}
		}
		ImGui::SameLine();
		if (ImGui::Button(">")) {
			const int cur = rig::activePageIndex();
			if (rig::pageLayout() == rig::PageLayout::Spread) {
				if (cur <= 0) {
					rig::focusPage(1);
				} else {
					rig::focusPage(cur + 2);
				}
			} else {
				rig::focusPage(cur + 1);
			}
		}
		ImGui::SameLine();
		if (ImGui::Button("Fit")) {
			rig::fitPages();
		}
		ImGui::TextUnformatted("Drag canvas to pan. Wheel zooms.");

		ImGui::Separator();
		ImGui::TextUnformatted("Pages");
		auto* engine = getEngine();
		auto* ecs = engine ? engine->getECSManager() : nullptr;
		if (ImGui::BeginChild("page-list", ImVec2(0, 0), ImGuiChildFlags_Borders)) {
			for (int i = 0; i < n; ++i) {
				char label[160];
				const auto e = rig::pageEntity(i);
				if (ecs && e != entt::null && ecs->hasComponent<rigkit::ecs::CPage>(e)) {
					const auto& page = ecs->getComponent<rigkit::ecs::CPage>(e);
					std::snprintf(label, sizeof(label), "%s  %.0fx%.0f###p%d", page.name.c_str(),
								  page.width, page.height, i);
				} else {
					std::snprintf(label, sizeof(label), "Page %d###p%d", i + 1, i);
				}
				if (ImGui::Selectable(label, i == rig::activePageIndex())) {
					rig::focusPage(i);
				}
			}
		}
		ImGui::EndChild();
	}
};

} // namespace rigkit
