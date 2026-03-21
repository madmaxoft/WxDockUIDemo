#include <wx/wx.h>
#include <wx/popupwin.h>
#include <wx/display.h>

class OverlayFrame: public wxPopupWindow
{
public:
	OverlayFrame():
		wxPopupWindow(nullptr)
		/*
		wxFrame(
			nullptr,
			wxID_ANY,
			"",
			wxDefaultPosition,
			wxDefaultSize,
			wxFRAME_NO_TASKBAR | wxSTAY_ON_TOP | wxBORDER_NONE | wxFRAME_SHAPED
		)
		*/
	{
		SetWindowStyleFlag(wxFRAME_NO_TASKBAR | wxSTAY_ON_TOP | wxBORDER_NONE | wxFRAME_SHAPED);
		SetBackgroundStyle(wxBG_STYLE_PAINT);
		SetBackgroundColour(wxColour(0, 0, 0, wxALPHA_TRANSPARENT));
		SetTransparent(0);
		wxDisplay display(0U);
		wxRect screenRect = display.GetGeometry();
		int width  = screenRect.GetWidth() - 50;
		int height = screenRect.GetHeight();
		SetSize(
			screenRect.GetX(),
			screenRect.GetY(),
			width,
			height
		);
	}
};





class MainFrame: public wxFrame
{
public:
	MainFrame():
		wxFrame(
			nullptr,
			wxID_ANY,
			"Overlay Demo",
			wxDefaultPosition,
			wxSize(800, 600)
		),
		mOverlay(nullptr)
	{
		Bind(wxEVT_LEFT_DOWN, &MainFrame::onLeftDown, this);
		Bind(wxEVT_LEFT_UP,   &MainFrame::onLeftUp,   this);
	}

private:

	void onLeftDown(wxMouseEvent & aEvent)
	{
		if (mOverlay == nullptr)
		{
			mOverlay = new OverlayFrame();
			mOverlay->Show();
			mOverlay->Raise();
		}

		aEvent.Skip();
	}


	void onLeftUp(wxMouseEvent & aEvent)
	{
		if ((mOverlay != nullptr))
		{
			mOverlay->Destroy();
			mOverlay = nullptr;
		}

		aEvent.Skip();
	}

private:
	OverlayFrame * mOverlay;
};





class FullScreenOverlayExperiment: public wxApp
{
public:
	virtual bool OnInit() override
	{
		MainFrame * frame = new MainFrame();
		frame->Show();
		return true;
	}
};

wxIMPLEMENT_APP(FullScreenOverlayExperiment);
