#include <wx/wx.h>
#include <WxDockUI/DockSystem.hpp>





class MainFrame:
	public wxFrame
{
public:
	MainFrame() :
		wxFrame(nullptr, wxID_ANY, "wxDockUI Demo", wxDefaultPosition, wxSize(1200, 800))
	{
		mDockSystem.manageWindow(*this);
		createPanes();
	}

private:

	WxDockUI::DockSystem mDockSystem;


	void createPanes()
	{
		auto * projectPane    = new wxTextCtrl(this, wxID_ANY, "Project",    wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * outputPane     = new wxTextCtrl(this, wxID_ANY, "Output",     wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * propertiesPane = new wxTextCtrl(this, wxID_ANY, "Properties", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * editorPane     = new wxTextCtrl(this, wxID_ANY, "Editor",     wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * editorPane2    = new wxTextCtrl(this, wxID_ANY, "Editor 2",   wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * resourcesPane  = new wxTextCtrl(this, wxID_ANY, "Resources",  wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);

		mDockSystem.addPane(*this, resourcesPane, "resources",
			WxDockUI::PaneInfo()
				.caption("Resources")
				.left()
				.bestSize(250, 400)
		);

		mDockSystem.addPane(*this, projectPane, "project",
			WxDockUI::PaneInfo()
				.caption("Project")
				.left()
				.bestSize(250, 400)
		);

		mDockSystem.addPane(*this, outputPane, "output",
			WxDockUI::PaneInfo()
				.caption("Output")
				.bottom()
				.bestSize(800, 200)
		);

		mDockSystem.addPane(*this, propertiesPane, "properties",
			WxDockUI::PaneInfo()
				.caption("Properties")
				.right()
				.bestSize(250, 400)
		);

		mDockSystem.addPane(*this, editorPane, "editor",
			WxDockUI::PaneInfo()
				.caption("Editor")
				.center()
		);
		mDockSystem.addPane(*this, editorPane2, "editor-2",
			WxDockUI::PaneInfo()
				.caption("Editor 2")
				.center()
		);
	}
};





class DemoApp:
	public wxApp
{
public:
	bool OnInit() override
	{
		auto * frame = new MainFrame();
		frame->Show();
		return true;
	}
};

wxIMPLEMENT_APP(DemoApp);
