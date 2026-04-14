#include <WxDockUI/Internal/LayoutOps.hpp>
#include <WxDockUI/Enums.hpp>
#include <iostream>




#define CHECK(cond) \
	do \
	{ \
		if (!(cond)) \
		{ \
			std::cerr << "CHECK FAILED: " #cond \
				<< " at " << __FILE__ << ":" << __LINE__ \
				<< std::endl; \
			root.dump(std::cout, 1); \
			std::abort(); \
		} \
	} while (false)





using namespace WxDockUI::Layout;





namespace TestInsertCenterPane
{

	void intoEmptyLayout()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("1", WxDockUI::DockPosition::Center));

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Pane);
		CHECK(root.child()->asPaneNode()->paneId() == "1");
		CHECK(root.child()->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(root.child()->parent() == &root);
	}





	void paneTurnsIntoTab()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("1"));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("2"));

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
		const auto & panes = static_cast<TabNode *>(root.child())->panes();
		CHECK(panes.size() == 2);
		CHECK(panes[0]->paneId() == "1");
		CHECK(panes[0]->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(panes[0]->parent() == root.child());
		CHECK(panes[1]->paneId() == "2");
		CHECK(panes[1]->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(panes[1]->parent() == root.child());
		CHECK(panes[1]->parent()->parent() == &root);
	}





	/** Tests that a pane is moved, not destroyed-and-recreated, when converting from PaneNode to TabNode. */
	void paneConvertedWithoutLoss()
	{
		RootNode root;
		auto pane1 = std::make_unique<PaneNode>("A");
		auto * pane1Raw = pane1.get();
		Ops::insertCenterPane(root, std::move(pane1));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("B"));

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
		auto * tabNode = root.child()->asTabNode();
		CHECK(tabNode->panes()[0].get() == pane1Raw);
		CHECK(tabNode->panes()[0]->intendedDockPos() == WxDockUI::DockPosition::Center);
	}





	void appendToTab()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("1"));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("2"));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("3"));

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
		const auto & panes = root.child()->asTabNode()->panes();
		CHECK(panes.size() == 3);
		CHECK(panes[0]->paneId() == "1");
		CHECK(panes[1]->paneId() == "2");
		CHECK(panes[2]->paneId() == "3");
		CHECK(panes[0]->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(panes[1]->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(panes[2]->intendedDockPos() == WxDockUI::DockPosition::Center);
	}





	void activeIndexAfterInsert()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("10"));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("20"));

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
		CHECK(root.child()->asTabNode()->activeIndex() == 1);
	}

}  // namespace TestInsertCenterPane




namespace TestInsertEdgePane
{

	void intoEmptyRoot()
	{
		RootNode root;
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("L"), WxDockUI::DockPosition::Left, 100);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Pane);
		CHECK(root.child()->asPaneNode()->paneId() == "L");
		CHECK(root.child()->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Left);
	}




	void withExistingPane()
	{
		RootNode root;

		// Start with a center pane
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("C"));

		// Insert left
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("L"), WxDockUI::DockPosition::Left, 100);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Split);
		auto * splitNode = static_cast<SplitNode *>(root.child());
		CHECK(splitNode->orientation() == SplitOrientation::Horizontal);
		CHECK(splitNode->children().size() == 2);
		CHECK(splitNode->children()[0].mNode->type() == NodeType::Pane);
		CHECK(splitNode->children()[0].mNode->asPaneNode()->paneId() == "L");
		CHECK(splitNode->children()[0].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Left);
		CHECK(splitNode->children()[1].mNode->type() == NodeType::Pane);
		CHECK(splitNode->children()[1].mNode->asPaneNode()->paneId() == "C");
		CHECK(splitNode->children()[1].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Center);
	}





	void paneRight()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("C"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("R"), WxDockUI::DockPosition::Right, 100);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Split);
		auto * splitNode = root.child()->asSplitNode();
		CHECK(splitNode->orientation() == SplitOrientation::Horizontal);
		CHECK(splitNode->children().size() == 2);
		CHECK(splitNode->children()[0].mNode->type() == NodeType::Pane);
		CHECK(splitNode->children()[0].mNode->asPaneNode()->paneId() == "C");
		CHECK(splitNode->children()[0].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(splitNode->children()[1].mNode->type() == NodeType::Pane);
		CHECK(splitNode->children()[1].mNode->asPaneNode()->paneId() == "R");
		CHECK(splitNode->children()[1].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Right);
	}





	void paneTop()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("C"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("T"), WxDockUI::DockPosition::Top, 100);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Split);
		auto * splitNode = root.child()->asSplitNode();
		CHECK(splitNode->orientation() == SplitOrientation::Vertical);
		CHECK(splitNode->children().size() == 2);
		CHECK(splitNode->children()[0].mNode->type() == NodeType::Pane);
		CHECK(splitNode->children()[0].mNode->asPaneNode()->paneId() == "T");
		CHECK(splitNode->children()[0].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Top);
		CHECK(splitNode->children()[1].mNode->type() == NodeType::Pane);
		CHECK(splitNode->children()[1].mNode->asPaneNode()->paneId() == "C");
		CHECK(splitNode->children()[1].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Center);
	}





	void paneBottom()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("C"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("B"), WxDockUI::DockPosition::Bottom, 100);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Split);
		auto * splitNode = root.child()->asSplitNode();
		CHECK(splitNode->orientation() == SplitOrientation::Vertical);
		CHECK(splitNode->children().size() == 2);
		CHECK(splitNode->children()[0].mNode->asPaneNode()->paneId() == "C");
		CHECK(splitNode->children()[0].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Center);
		CHECK(splitNode->children()[1].mNode->asPaneNode()->paneId() == "B");
		CHECK(splitNode->children()[1].mNode->asPaneNode()->intendedDockPos() == WxDockUI::DockPosition::Bottom);
	}





	void intoExistingSplit()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("C1"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("L1"), WxDockUI::DockPosition::Left,  100);
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("R1"), WxDockUI::DockPosition::Right, 100);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Split);
		auto * splitNode = root.child()->asSplitNode();
		CHECK(splitNode->children().size() == 3);
		CHECK(splitNode->children()[0].mNode->asPaneNode()->paneId() == "L1");
		CHECK(splitNode->children()[1].mNode->asPaneNode()->paneId() == "C1");
		CHECK(splitNode->children()[2].mNode->asPaneNode()->paneId() == "R1");
	}

}  // namespace TestInsertEdgePane





namespace TestRemovePane
{

	void fromTab()
	{
		RootNode root;
		auto tab = std::make_unique<TabNode>();
		tab->insertPane(std::make_unique<PaneNode>("A"), 0);
		tab->insertPane(std::make_unique<PaneNode>("B"), 1);
		root.setChild(std::move(tab));
		auto removed = Ops::removePane(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(removed != nullptr);
		CHECK(removed->type() == NodeType::Pane);
		CHECK(removed->paneId() == "A");
		auto remainingTab = root.child()->asTabNode();
		CHECK(remainingTab != nullptr);
		CHECK(remainingTab->panes().size() == 1);
		CHECK(remainingTab->panes()[0]->paneId() == "B");
	}





	void fromSplit()
	{
		RootNode root;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		root.setChild(std::move(split));
		auto removed = Ops::removePane(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(removed != nullptr);
		CHECK(removed->type() == NodeType::Pane);
		CHECK(removed->paneId() == "A");
		auto pane = root.child()->asPaneNode();  // Split should have collapsed into a single pane
		CHECK(pane != nullptr);
		CHECK(pane->paneId() == "B");
	}





	void fromSplitAndCollapse()
	{
		RootNode root;
		auto split1 = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split1->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split1->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		auto split2 = std::make_unique<SplitNode>(SplitOrientation::Vertical);
		split2->insertChild(std::move(split1), 1, true, 0);
		split2->insertChild(std::make_unique<PaneNode>("C"), 1, true, 1);
		root.setChild(std::move(split2));
		auto removed = Ops::removePane(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(removed != nullptr);
		CHECK(removed->type() == NodeType::Pane);
		CHECK(removed->paneId() == "A");
		auto split = root.child()->asSplitNode();
		CHECK(split != nullptr);
		CHECK(split->children().size() == 2);
		CHECK(split->children()[0].mNode->asPaneNode() != nullptr);
		CHECK(split->children()[0].mNode->asPaneNode()->paneId() == "B");
		CHECK(split->children()[1].mNode->asPaneNode() != nullptr);
		CHECK(split->children()[1].mNode->asPaneNode()->paneId() == "C");
	}





	void rootPane()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("A"));
		auto removed = Ops::removePane(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(removed != nullptr);
		CHECK(removed->type() == NodeType::Pane);
		CHECK(removed->paneId() == "A");
		CHECK(root.child() == nullptr);
	}





	void notFound()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("A"));

		auto removed = Ops::removePane(root, "Z");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(removed == nullptr);
	}

}  // namespace TestRemovePane





namespace TestMovePaneToTab
{
	void splitToTab()
	{
		RootNode root;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		auto leftTab = std::make_unique<TabNode>();
		leftTab->insertPane(std::make_unique<PaneNode>("A"), 0);
		auto rightTab = std::make_unique<TabNode>();
		rightTab->insertPane(std::make_unique<PaneNode>("B"), 0);
		TabNode * rightTabPtr = rightTab.get();
		split->insertChild(std::move(leftTab),  1, true, 0);
		split->insertChild(std::move(rightTab), 1, true, 1);
		root.setChild(std::move(split));

		bool isMoved = Ops::movePaneToTab(root, "A", *rightTabPtr, 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		CHECK(rightTabPtr->panes().size() == 2);
		CHECK(rightTabPtr->panes()[0]->paneId() == "B");
		CHECK(rightTabPtr->panes()[1]->paneId() == "A");
	}




	void crossRoot()
	{
		RootNode root, dstRoot;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		root.setChild(std::move(split));
		auto tab = std::make_unique<TabNode>();
		tab->insertPane(std::make_unique<PaneNode>("C"), 0);
		tab->insertPane(std::make_unique<PaneNode>("D"), 1);
		dstRoot.setChild(std::move(tab));

		bool isMoved = Ops::movePaneToTab(root, "A", dstRoot, *(dstRoot.child()->asTabNode()), 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(Ops::validateLayoutTree(dstRoot, &std::cout));
		CHECK(isMoved);
		CHECK(root.child()->type() == NodeType::Pane);
		CHECK(root.child()->asPaneNode()->paneId() == "B");
		CHECK(dstRoot.child()->type() == NodeType::Tab);
		auto rootTab = dstRoot.child()->asTabNode();
		CHECK(rootTab->panes().size() == 3);
		CHECK(rootTab->pane(0)->paneId() == "C");
		CHECK(rootTab->pane(1)->paneId() == "A");
		CHECK(rootTab->pane(2)->paneId() == "D");
	}

}  // namespace TestMovePaneToTab





namespace TestMovePaneToNodeEdge
{

	void rootChildLeft()
	{
		// Moving a pane to the left edge of the root's direct child
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("Center"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Right, 100);

		BaseNode * centerNode = root.child()->asSplitNode()->children()[0].mNode.get();
		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *centerNode, WxDockUI::DockPosition::Left);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		CHECK(root.child()->type() == NodeType::Split);
		auto split = root.child()->asSplitNode();
		CHECK(split->orientation() == SplitOrientation::Horizontal);
		CHECK(split->children().size() == 2);
		CHECK(split->children()[0].mNode->asPaneNode()->paneId() == "ToMove");
		CHECK(split->children()[1].mNode->asPaneNode()->paneId() == "Center");
	}





	void rootChildRight()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("Center"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Left, 100);

		BaseNode * centerNode = root.child()->asSplitNode()->children()[1].mNode.get();
		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *centerNode, WxDockUI::DockPosition::Right);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		auto split = root.child()->asSplitNode();
		CHECK(split->orientation() == SplitOrientation::Horizontal);
		CHECK(split->children().size() == 2);
		CHECK(split->children()[0].mNode->asPaneNode()->paneId() == "Center");
		CHECK(split->children()[1].mNode->asPaneNode()->paneId() == "ToMove");
	}





	void rootChildTop()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("Center"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Bottom, 100);

		BaseNode * centerNode = root.child()->asSplitNode()->children()[0].mNode.get();
		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *centerNode, WxDockUI::DockPosition::Top);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		auto split = root.child()->asSplitNode();
		CHECK(split->orientation() == SplitOrientation::Vertical);
		CHECK(split->children().size() == 2);
		CHECK(split->children()[0].mNode->asPaneNode()->paneId() == "ToMove");
		CHECK(split->children()[1].mNode->asPaneNode()->paneId() == "Center");
	}





	void rootChildBottom()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("Center"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Top, 100);

		BaseNode * centerNode = root.child()->asSplitNode()->children()[1].mNode.get();
		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *centerNode, WxDockUI::DockPosition::Bottom);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		auto split = root.child()->asSplitNode();
		CHECK(split->orientation() == SplitOrientation::Vertical);
		CHECK(split->children().size() == 2);
		CHECK(split->children()[0].mNode->asPaneNode()->paneId() == "Center");
		CHECK(split->children()[1].mNode->asPaneNode()->paneId() == "ToMove");
	}





	void compatibleSplitInsertBefore()
	{
		// Parent is already a horizontal split, insert before the target
		RootNode root;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("Left"),   1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("Target"), 1, true, 1);
		split->insertChild(std::make_unique<PaneNode>("Right"),  1, true, 2);
		BaseNode * targetNode = split->children()[1].mNode.get();
		root.setChild(std::move(split));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Top, 100);

		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *targetNode, WxDockUI::DockPosition::Left);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		// Should remove the vertical split and then reuse the existing horizontal split at the root
		auto horzSplit = root.child()->asSplitNode();
		CHECK(horzSplit != nullptr);
		CHECK(horzSplit->orientation() == SplitOrientation::Horizontal);
		CHECK(horzSplit->children().size() == 4);
		CHECK(horzSplit->children()[0].mNode->asPaneNode()->paneId() == "Left");
		CHECK(horzSplit->children()[1].mNode->asPaneNode()->paneId() == "ToMove");
		CHECK(horzSplit->children()[2].mNode->asPaneNode()->paneId() == "Target");
		CHECK(horzSplit->children()[3].mNode->asPaneNode()->paneId() == "Right");}





	void compatibleSplitInsertAfter()
	{
		// Parent is already a horizontal split, insert after the target
		RootNode root;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("Left"),   1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("Target"), 1, true, 1);
		split->insertChild(std::make_unique<PaneNode>("Right"),  1, true, 2);
		BaseNode * targetNode = split->children()[1].mNode.get();
		root.setChild(std::move(split));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Top, 100);

		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *targetNode, WxDockUI::DockPosition::Right);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		auto horzSplit = root.child()->asSplitNode();
		CHECK(horzSplit != nullptr);
		CHECK(horzSplit->orientation() == SplitOrientation::Horizontal);
		CHECK(horzSplit->children().size() == 4);
		CHECK(horzSplit->children()[0].mNode->asPaneNode()->paneId() == "Left");
		CHECK(horzSplit->children()[1].mNode->asPaneNode()->paneId() == "Target");
		CHECK(horzSplit->children()[2].mNode->asPaneNode()->paneId() == "ToMove");
		CHECK(horzSplit->children()[3].mNode->asPaneNode()->paneId() == "Right");}





	void incompatibleSplitCreatesNewSplit()
	{
		// Parent is a vertical split, but we want horizontal docking
		RootNode root;
		auto vertSplit = std::make_unique<SplitNode>(SplitOrientation::Vertical);
		vertSplit->insertChild(std::make_unique<PaneNode>("Top"),    1, true, 0);
		vertSplit->insertChild(std::make_unique<PaneNode>("Target"), 1, true, 1);
		auto targetNode = vertSplit->children()[1].mNode.get();
		root.setChild(std::move(vertSplit));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Bottom, 100);

		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *targetNode, WxDockUI::DockPosition::Left);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		auto vertSplitResult = root.child()->asSplitNode();
		CHECK(vertSplitResult->orientation() == SplitOrientation::Vertical);
		CHECK(vertSplitResult->children().size() == 2);
		CHECK(vertSplitResult->children()[0].mNode->asPaneNode()->paneId() == "Top");
		// The second child should be a new horizontal split containing ToMove and Target
		auto horzSplit = vertSplitResult->children()[1].mNode->asSplitNode();
		CHECK(horzSplit != nullptr);
		CHECK(horzSplit->orientation() == SplitOrientation::Horizontal);
		CHECK(horzSplit->children().size() == 2);
		CHECK(horzSplit->children()[0].mNode->asPaneNode()->paneId() == "ToMove");
		CHECK(horzSplit->children()[1].mNode->asPaneNode()->paneId() == "Target");
	}





	void tabNodeOperatesOnWholeTab()
	{
		// When target is a pane inside a tab, the operation should work on the entire tab
		RootNode root;
		auto tab = std::make_unique<TabNode>();
		tab->insertPane(std::make_unique<PaneNode>("TabPane1"), 0);
		tab->insertPane(std::make_unique<PaneNode>("TabPane2"), 1);
		PaneNode * targetPane = tab->panes()[0].get();
		root.setChild(std::move(tab));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("ToMove"), WxDockUI::DockPosition::Right, 100);

		bool isMoved = Ops::movePaneToNodeEdge(root, "ToMove", *targetPane, WxDockUI::DockPosition::Left);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(isMoved);
		// Should create a horizontal split with ToMove on left, Tab on right
		auto split = root.child()->asSplitNode();
		CHECK(split != nullptr);
		CHECK(split->orientation() == SplitOrientation::Horizontal);
		CHECK(split->children().size() == 2);
		CHECK(split->children()[0].mNode->asPaneNode()->paneId() == "ToMove");
		auto resultTab = split->children()[1].mNode->asTabNode();
		CHECK(resultTab != nullptr);
		CHECK(resultTab->panes().size() == 2);
		CHECK(resultTab->panes()[0]->paneId() == "TabPane1");
		CHECK(resultTab->panes()[1]->paneId() == "TabPane2");
	}





	void notFound()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("Target"));

		bool isMoved = Ops::movePaneToNodeEdge(root, "NonExistent", *root.child(), WxDockUI::DockPosition::Left);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(!isMoved);
	}





	void crossRoot()
	{
		RootNode root, dstRoot;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		root.setChild(std::move(split));
		auto tab = std::make_unique<TabNode>();
		tab->insertPane(std::make_unique<PaneNode>("C"), 0);
		tab->insertPane(std::make_unique<PaneNode>("D"), 1);
		dstRoot.setChild(std::move(tab));

		bool isMoved = Ops::movePaneToNodeEdge(root, "A", dstRoot, *dstRoot.child(), WxDockUI::DockPosition::Top);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(Ops::validateLayoutTree(dstRoot, &std::cout));
		CHECK(isMoved);
		CHECK(dstRoot.child()->type() == NodeType::Split);
		auto rootSplit = dstRoot.child()->asSplitNode();
		CHECK(rootSplit != nullptr);
		CHECK(rootSplit->orientation() == SplitOrientation::Vertical);
		CHECK(rootSplit->children().size() == 2);
		CHECK(rootSplit->child(0)->type() == NodeType::Pane);
		CHECK(rootSplit->child(0)->asPaneNode()->paneId() == "A");
		CHECK(rootSplit->child(1)->type() == NodeType::Tab);
		auto rootTab = rootSplit->child(1)->asTabNode();
		CHECK(rootTab->panes().size() == 2);
		CHECK(rootTab->pane(0)->paneId() == "C");
		CHECK(rootTab->pane(1)->paneId() == "D");
		CHECK(root.child()->type() == NodeType::Pane);
		auto rootPane = root.child()->asPaneNode();
		CHECK(rootPane->paneId() == "B");
	}

} // namespace TestMovePaneToNodeEdge





namespace TestWrapPaneInTab
{

	void rootChild()
	{
		RootNode root;
		root.setChild(std::make_unique<PaneNode>("A"));

		auto * tab = Ops::wrapPaneInTab(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(tab != nullptr);
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
		CHECK(root.child()->asTabNode() == tab);
		CHECK(tab->panes().size() == 1);
		CHECK(tab->activeIndex() == 0);
		CHECK(tab->panes()[0]->type() == NodeType::Pane);
	}





	void splitChild()
	{
		RootNode root;

		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		root.setChild(std::move(split));

		auto * tab = Ops::wrapPaneInTab(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(tab != nullptr);
		CHECK(tab->type() == NodeType::Tab);
		CHECK(tab->panes().size() == 1);
		CHECK(tab->activeIndex() == 0);
		auto * rootSplit = root.child()->asSplitNode();
		CHECK(rootSplit->children().size() == 2);
		CHECK(rootSplit->child(0)->type() == NodeType::Tab);
		CHECK(rootSplit->child(1)->type() == NodeType::Pane);
	}





	void alreadyTabbed()
	{
		RootNode root;
		auto tab = std::make_unique<TabNode>();
		tab->insertPane(std::make_unique<PaneNode>("A"), 0);
		tab->insertPane(std::make_unique<PaneNode>("B"), 1);
		root.setChild(std::move(tab));

		auto * result = Ops::wrapPaneInTab(root, "A");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(result != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
		CHECK(root.child()->asTabNode() == result);
		CHECK(result->panes().size() == 2);
	}





	void missingPane()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));

		auto * result = Ops::wrapPaneInTab(root, "X");

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(result == nullptr);
	}

}  // namespace TestWrapPaneInTab





namespace TestMergePanesIntoTab
{

	void createsTab()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("B"), WxDockUI::DockPosition::Right, 100);

		Ops::mergePanesIntoTab(root, "B", "A", 0);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child()->type() == NodeType::Tab);
		auto * tab = root.child()->asTabNode();
		CHECK(tab->panes().size() == 2);
		CHECK(tab->panes()[0]->paneId() == "B");
		CHECK(tab->panes()[1]->paneId() == "A");
	}





	void intoExistingTab()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("B"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("C"), WxDockUI::DockPosition::Right, 100);

		Ops::mergePanesIntoTab(root, "C", "A", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		auto * tab = root.child()->asTabNode();
		CHECK(tab != nullptr);
		CHECK(tab->panes().size() == 3);
		CHECK(tab->activeIndex() == 2);
	}





	void sourceRemovedFromOriginalSplit()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("B"), WxDockUI::DockPosition::Right, 100);

		Ops::mergePanesIntoTab(root, "B", "A", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child()->type() == NodeType::Tab);
	}





	void moveBetweenTabs()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("B"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("C"), WxDockUI::DockPosition::Right, 100);

		Ops::mergePanesIntoTab(root, "C", "A", 1);
		Ops::mergePanesIntoTab(root, "B", "A", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		auto * tab = root.child()->asTabNode();
		CHECK(tab != nullptr);
		CHECK(tab->panes().size() == 3);
		CHECK(tab->activeIndex() == 2);
	}





	void splitCollapsesAfterMove()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));
		Ops::insertEdgePane(root, std::make_unique<PaneNode>("B"), WxDockUI::DockPosition::Right, 100);

		Ops::mergePanesIntoTab(root, "B", "A", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child()->type() == NodeType::Tab);
	}





	void missingSourceDoesNothing()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));

		Ops::mergePanesIntoTab(root, "X", "A", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child()->type() == NodeType::Pane);
	}





	void paneOntoItself()
	{
		RootNode root;
		Ops::insertCenterPane(root, std::make_unique<PaneNode>("A"));

		bool isMerged = Ops::mergePanesIntoTab(root, "A", "A", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(!isMerged);
		CHECK(root.child()->type() == NodeType::Pane);
	}




	void crossRoot()
	{
		RootNode root, dstRoot;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		root.setChild(std::move(split));
		auto tab = std::make_unique<TabNode>();
		tab->insertPane(std::make_unique<PaneNode>("C"), 0);
		tab->insertPane(std::make_unique<PaneNode>("D"), 1);
		dstRoot.setChild(std::move(tab));

		bool isMerged = Ops::mergePanesIntoTab(root, "A", dstRoot, "C", 1);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(Ops::validateLayoutTree(dstRoot, &std::cout));
		CHECK(isMerged);
		CHECK(root.child()->type() == NodeType::Pane);
		CHECK(root.child()->asPaneNode()->paneId() == "B");
		CHECK(dstRoot.child()->type() == NodeType::Tab);
		auto rootTab = dstRoot.child()->asTabNode();
		CHECK(rootTab->panes().size() == 3);
		CHECK(rootTab->pane(0)->paneId() == "C");
		CHECK(rootTab->pane(1)->paneId() == "A");
		CHECK(rootTab->pane(2)->paneId() == "D");
	}

}  // namespace TestMergePanesIntoTab





namespace TestMergeSameOrientationSplits
{

	void noOp()
	{
		SplitNode root(SplitOrientation::Horizontal);
		root.insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		root.insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);

		Ops::mergeSameOrientationSplits(root);

		CHECK(root.children().size() == 2);
		CHECK(root.child(0)->asPaneNode()->paneId() == "A");
		CHECK(root.child(1)->asPaneNode()->paneId() == "B");
	}




	void directChild()
	{
		SplitNode root(SplitOrientation::Horizontal);
		root.insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		auto childSplit = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		childSplit->insertChild(std::make_unique<PaneNode>("B"), 1, true, 0);
		childSplit->insertChild(std::make_unique<PaneNode>("C"), 1, true, 1);
		root.insertChild(std::move(childSplit), 1, true, 1);

		Ops::mergeSameOrientationSplits(root);

		CHECK(root.children().size() == 3);
		CHECK(root.child(0)->asPaneNode()->paneId() == "A");
		CHECK(root.child(1)->asPaneNode()->paneId() == "B");
		CHECK(root.child(2)->asPaneNode()->paneId() == "C");
	}





	void differentOrientation()
	{
		SplitNode root(SplitOrientation::Horizontal);
		auto childSplit = std::make_unique<SplitNode>(SplitOrientation::Vertical);
		childSplit->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		root.insertChild(std::move(childSplit), 1, true, 0);

		Ops::mergeSameOrientationSplits(root);

		CHECK(root.children().size() == 1);
		CHECK(root.child(0)->asSplitNode() != nullptr);
	}





	void recursiveChain()
	{
		SplitNode root(SplitOrientation::Horizontal);
		auto level1 = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		auto level2 = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		level2->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		level2->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		level1->insertChild(std::move(level2), 1, true, 0);
		root.insertChild(std::move(level1), 1, true, 0);

		Ops::mergeSameOrientationSplits(root);

		CHECK(root.children().size() == 2);
		CHECK(root.child(0)->asPaneNode()->paneId() == "A");
		CHECK(root.child(1)->asPaneNode()->paneId() == "B");
	}





	void parentPointers()
	{
		SplitNode root(SplitOrientation::Horizontal);
		auto childSplit = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		childSplit->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		root.insertChild(std::move(childSplit), 1, true, 0);

		Ops::mergeSameOrientationSplits(root);

		CHECK(root.children().size() == 1);
		CHECK(root.child(0)->parent() == &root);
	}

}  // namespace TestMergeSameOrientationSplits





namespace TestCleanup
{

	void collapseSingleChildSplit()
	{
		RootNode root;
		auto split = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		root.setChild(std::move(split));

		Ops::cleanup(root);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Pane);
		CHECK(root.child()->asPaneNode()->paneId() == "A");
	}





	void mergeSameOrientationSplits()
	{
		RootNode root;
		auto outer = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		auto inner = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		inner->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		inner->insertChild(std::make_unique<PaneNode>("B"), 1, true, 1);
		outer->insertChild(std::move(inner), 1, true, 0);
		outer->insertChild(std::make_unique<PaneNode>("C"), 1, true, 1);
		root.setChild(std::move(outer));

		Ops::cleanup(root);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		auto * split = root.child()->asSplitNode();
		CHECK(split != nullptr);
		CHECK(split->children().size() == 3);
		CHECK(split->child(0)->type() == NodeType::Pane);
		CHECK(split->child(0)->asPaneNode()->paneId() == "A");
		CHECK(split->child(1)->type() == NodeType::Pane);
		CHECK(split->child(1)->asPaneNode()->paneId() == "B");
		CHECK(split->child(2)->type() == NodeType::Pane);
		CHECK(split->child(2)->asPaneNode()->paneId() == "C");
	}





	void recursiveNormalization()
	{
		RootNode root;
		auto split1 = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		auto split2 = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		auto split3 = std::make_unique<SplitNode>(SplitOrientation::Horizontal);
		split3->insertChild(std::make_unique<PaneNode>("A"), 1, true, 0);
		split2->insertChild(std::move(split3), 1, true, 0);
		split1->insertChild(std::move(split2), 1, true, 0);
		root.setChild(std::move(split1));

		Ops::cleanup(root);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child()->type() == NodeType::Pane);
		CHECK(root.child()->asPaneNode()->paneId() == "A");
	}





	void keepsEmptyTabNode()
	{
		RootNode root;
		root.setChild(std::make_unique<TabNode>());

		Ops::cleanup(root);

		CHECK(Ops::validateLayoutTree(root, &std::cout));
		CHECK(root.child() != nullptr);
		CHECK(root.child()->type() == NodeType::Tab);
	}

}  // namespace TestCleanup





int main()
{
	TestInsertCenterPane::intoEmptyLayout();
	TestInsertCenterPane::paneTurnsIntoTab();
	TestInsertCenterPane::paneConvertedWithoutLoss();
	TestInsertCenterPane::appendToTab();
	TestInsertCenterPane::activeIndexAfterInsert();

	TestInsertEdgePane::intoEmptyRoot();
	TestInsertEdgePane::withExistingPane();
	TestInsertEdgePane::paneRight();
	TestInsertEdgePane::paneTop();
	TestInsertEdgePane::paneBottom();
	TestInsertEdgePane::intoExistingSplit();

	TestRemovePane::fromTab();
	TestRemovePane::fromSplit();
	TestRemovePane::fromSplitAndCollapse();
	TestRemovePane::rootPane();
	TestRemovePane::notFound();

	TestMovePaneToTab::splitToTab();
	TestMovePaneToTab::crossRoot();

	TestMovePaneToNodeEdge::rootChildLeft();
	TestMovePaneToNodeEdge::rootChildRight();
	TestMovePaneToNodeEdge::rootChildTop();
	TestMovePaneToNodeEdge::rootChildBottom();
	TestMovePaneToNodeEdge::compatibleSplitInsertBefore();
	TestMovePaneToNodeEdge::compatibleSplitInsertAfter();
	TestMovePaneToNodeEdge::incompatibleSplitCreatesNewSplit();
	TestMovePaneToNodeEdge::tabNodeOperatesOnWholeTab();
	TestMovePaneToNodeEdge::notFound();
	TestMovePaneToNodeEdge::crossRoot();

	TestWrapPaneInTab::rootChild();
	TestWrapPaneInTab::splitChild();
	TestWrapPaneInTab::alreadyTabbed();
	TestWrapPaneInTab::missingPane();

	TestMergePanesIntoTab::createsTab();
	TestMergePanesIntoTab::intoExistingTab();
	TestMergePanesIntoTab::sourceRemovedFromOriginalSplit();
	TestMergePanesIntoTab::moveBetweenTabs();
	TestMergePanesIntoTab::splitCollapsesAfterMove();
	TestMergePanesIntoTab::missingSourceDoesNothing();
	TestMergePanesIntoTab::paneOntoItself();
	TestMergePanesIntoTab::crossRoot();

	TestMergeSameOrientationSplits::noOp();
	TestMergeSameOrientationSplits::directChild();
	TestMergeSameOrientationSplits::differentOrientation();
	TestMergeSameOrientationSplits::recursiveChain();
	TestMergeSameOrientationSplits::parentPointers();

	TestCleanup::collapseSingleChildSplit();
	TestCleanup::mergeSameOrientationSplits();
	TestCleanup::recursiveNormalization();
	TestCleanup::keepsEmptyTabNode();

	std::cout << "All layout tests passed." << std::endl;
	return 0;
}
