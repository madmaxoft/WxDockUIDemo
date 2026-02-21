#include <wx/wx.h>
#include <WxDockUI/WxDockUI.h>





class MainFrame:
	public wxFrame
{
public:
	MainFrame() :
		wxFrame(nullptr, wxID_ANY, "wxDockUI Demo", wxDefaultPosition, wxSize(1200, 800)),
		mDockManager(*this, mDockSystem)
	{
		createPanes();
	}

private:

	WxDockUI::DockSystem mDockSystem;
	WxDockUI::FrameDockManager mDockManager;


	void createPanes()
	{
		auto * projectPane    = new wxTextCtrl(this, wxID_ANY, "Project",    wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * outputPane     = new wxTextCtrl(this, wxID_ANY, "Output",     wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * propertiesPane = new wxTextCtrl(this, wxID_ANY, "Properties", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * editorPane     = new wxTextCtrl(this, wxID_ANY, "Editor",     wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
		auto * editorPane2    = new wxTextCtrl(this, wxID_ANY, "Editor 2",   wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);

		mDockManager.addPane(projectPane,
			WxDockUI::PaneInfo("project")
				.caption("Project")
				.left()
				.bestSize(250, 400)
		);

		mDockManager.addPane(outputPane,
			WxDockUI::PaneInfo("output")
				.caption("Output")
				.bottom()
				.bestSize(800, 200)
		);

		mDockManager.addPane(propertiesPane,
			WxDockUI::PaneInfo("properties")
				.caption("Properties")
				.right()
				.bestSize(250, 400)
		);

		mDockManager.addPane(editorPane,
			WxDockUI::PaneInfo("editor")
				.caption("Editor")
				.center()
		);
		mDockManager.addPane(editorPane2,
			WxDockUI::PaneInfo("editor-2")
				.caption("Editor 2")
				.center()
		);

		mDockManager.updateLayout();

		std::cout << "Layout dump:\n";
		mDockManager.dumpLayout(std::cout);
		std::cout << "Layout dump done" << std::endl;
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
