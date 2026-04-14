#include <wx/wx.h>
#include <WxDockUI/DockSystem.hpp>





class MainFrame:
	public wxFrame
{
public:
	MainFrame(WxDockUI::DockSystem & aDockSystem):
		wxFrame(nullptr, wxID_ANY, "wxDockUI Demo", wxPoint(0, 0), wxSize(1200, 800)),
		mDockSystem(aDockSystem)
	{
		mDockSystem.manageWindow(*this);
		createPanes();
	}


private:

	WxDockUI::DockSystem & mDockSystem;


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





class SecondaryFrame:
	public wxFrame
{
public:
	SecondaryFrame(WxDockUI::DockSystem & aDockSystem):
		wxFrame(nullptr, wxID_ANY, "Secondary frame", wxPoint(1320, 0), wxSize(800, 600)),
		mDockSystem(aDockSystem)
	{
		mDockSystem.manageWindow(*this);
		createPanes();
	}

private:

	WxDockUI::DockSystem & mDockSystem;


	void createPanes()
	{
		auto * secondaryPane = new wxTextCtrl(this, wxID_ANY, "Secondary", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);

		mDockSystem.addPane(*this, secondaryPane, "secondary",
			WxDockUI::PaneInfo()
				.caption("Secondary")
				.center()
		);
	}
};





class DemoApp:
	public wxApp
{
	/** The dock system shared between the app frames. */
	WxDockUI::DockSystem mDockSystem;


public:

	bool OnInit() override
	{
		auto * frame = new MainFrame(mDockSystem);
		frame->Show();
		auto * secondary = new SecondaryFrame(mDockSystem);
		secondary->Show();
		auto * third = new wxFrame(nullptr, wxID_ANY, "Third frame", wxPoint(1320, 600), wxSize(800, 600));
		mDockSystem.manageWindow(*third);
		third->Show();
		return true;
	}
};

wxIMPLEMENT_APP(DemoApp);
