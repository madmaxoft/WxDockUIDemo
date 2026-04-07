#include <WxDockUI/DockSystem.hpp>
#include <WxDockUI/Internal/Layout.hpp>
#include <WxDockUI/Internal/LayoutOps.hpp>

#include <random>
#include <iostream>
#include <sstream>
#include <vector>




using namespace WxDockUI::Layout;





/** Collects the IDs of all panes in the subtree of the specified node. */
void collectPaneIds(const BaseNode * aNode, std::vector<std::string> & aOut)
{
	if (aNode == nullptr)
	{
		return;
	}

	switch (aNode->type())
	{
		case NodeType::Pane:
		{
			aOut.push_back(aNode->asPaneNode()->paneId());
			return;
		}

		case NodeType::Tab:
		{
			for (const auto & pane: aNode->asTabNode()->panes())
			{
				collectPaneIds(pane.get(), aOut);
			}
			return;
		}

		case NodeType::Split:
		{
			for (const auto & ch: aNode->asSplitNode()->children())
			{
				collectPaneIds(ch.mNode.get(), aOut);
			}
			return;
		}

		case NodeType::Root:
		{
			collectPaneIds(aNode->asRootNode()->child(), aOut);
			return;
		}
	}
}





static std::string makePaneId(int counter)
{
	return std::to_string(counter);
}





int main(int argc, char ** argv)
{
	unsigned int seed = 0;

	if (argc > 1)
	{
		seed = static_cast<unsigned int>(std::stoul(argv[1]));
	}
	else
	{
		seed = static_cast<unsigned int>(std::random_device{}());
	}
	std::mt19937 rng(seed);
	std::cout << "Seed: " << seed << std::endl;

	RootNode root;
	int paneCounter = 0;
	Ops::insertCenterPane(root, std::make_unique<PaneNode>(makePaneId(paneCounter++)));
	const int iterations = 5000;

	for (int i = 0; i < iterations; ++i)
	{
		if ((i % 1000) == 0)
		{
			std::cout << "  iteration " << i << std::endl;
		}
		std::vector<std::string> panes;
		collectPaneIds(&root, panes);

		if (panes.empty())
		{
			Ops::insertCenterPane(root, std::make_unique<PaneNode>(makePaneId(paneCounter++)));
			continue;
		}

		std::uniform_int_distribution<int> opDist(0, 6);
		int op = opDist(rng);

		std::uniform_int_distribution<size_t> paneDist(0, panes.size() - 1);

		std::string a = panes[paneDist(rng)];
		std::string b = panes[paneDist(rng)];

		switch (op)
		{
			case 0:
			{
				Ops::insertEdgePane(root, std::make_unique<PaneNode>(makePaneId(paneCounter++)), WxDockUI::DockPosition::Left, 100);
				break;
			}
			case 1:
			{
				Ops::insertEdgePane(root, std::make_unique<PaneNode>(makePaneId(paneCounter++)), WxDockUI::DockPosition::Right, 100);
				break;
			}
			case 2:
			{
				Ops::insertEdgePane(root, std::make_unique<PaneNode>(makePaneId(paneCounter++)), WxDockUI::DockPosition::Top, 100);
				break;
			}
			case 3:
			{
				Ops::insertEdgePane(root, std::make_unique<PaneNode>(makePaneId(paneCounter++)), WxDockUI::DockPosition::Bottom, 100);
				break;
			}
			case 4:
			{
				if (a != b)
				{
					Ops::mergePanesIntoTab(root, a, b, -1);
				}
				break;
			}
			case 5:
			{
				Ops::wrapPaneInTab(root, a);
				break;
			}
			case 6:
			{
				if (panes.size() > 1)
				{
					Ops::removePane(root, a);
				}
				break;
			}
		}

		Ops::cleanup(root);

		// Validate with output:
		std::ostringstream ss;
		if (!Ops::validateLayoutTree(root, &ss))
		{
			std::cout << "Validation failed at iteration " << i << ":\n";
			std::cout << "  Seed: " << seed << "\n";
			std::cout << "  Message: " << ss.str() << std::endl;
			return 1;
		}
	}

	std::cout << "Fuzz OK\n";
	return 0;
}
