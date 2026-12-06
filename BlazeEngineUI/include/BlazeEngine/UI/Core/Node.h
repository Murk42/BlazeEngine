#pragma once
#include "BlazeEngine/Core/Container/ArrayView.h"
#include "BlazeEngine/Core/Container/Array.h"
#include "BlazeEngine/UI/Core/Signal.h"
#include "BlazeEngine/UI/Core/NodeTransform.h"
#include "BlazeEngine/UI/Core/NodeFinalTransform.h"
#include "BlazeEngine/UI/Core/NodeTreeView.h"
#include "BlazeEngine/UI/Core/StyleManager.h"

namespace Blaze::UI
{
	class Screen;
	class Component;
	class Layout;

	class BLAZE_API Node
	{
	public:
		enum class HitStatus : uint8
		{
			NotHit = 0,
			HitBlocking = 1,
			HitNotBlocking = 2,
		};
		struct ChildChangedSignal : Signal<ChildChangedSignal>
		{
			enum class Type
			{
				ChildAdded,
				ChildRemoved
			};

			Type type;
			Node& node;
			Node& child;
		};
		struct ParentChangedSignal : Signal<ParentChangedSignal>
		{
			Node& node;
			Node& oldParent;
			Node& newParent;
		};

		/**
		 * @brief Called from within Screen::Update whenever the final transform changes, called before Node::UpdateTransform and Node::FinalTransformUpdated
		 */
		Signaler<Node&> FinalScaleUpdated;
		/**
		 * @brief Called from within Screen::Update whenever the final transform changes, called after Node::FinalScaleUpdated and Node::UpdateTransform
		 */
		Signaler<Node&> FinalTransformUpdated;
		/**
		 * @brief Called whenever the IsEnabled() value changes. This can happen when SetEnabledFlag gets called, or the node gets moved to be a predecessor to another node that has the opposite IsEnabled() value to this node
		 */
		Signaler<Node&> EnabledStateChanged;
		/**
		 * @brief Called when a child is created or destroyed
		 */
		Signaler<ChildChangedSignal> ChildChanged;

		Node(Node& parent);
		Node(Node& parent, const NodeTransform& transform);
		Node(const Node&) = delete;
		Node(Node&&) = delete;
		virtual ~Node(); 

		Node* GetParent() const;
		NodeTreeView GetTree();
		Node* GetNextNodeInTree() const;
		Node* GetPreviousNodeInTree() const;
		ArrayView<Node&> GetChildren() const;
		Screen& GetScreen() const;

		/**
		* @brief Sets the transform. While the node is an item of its parent's layout, the position, parentPivot and pivot
		* are set by the layout and changing them is an error, the size is the size the node asks the layout for. Along an
		* axis this node's own layout fits to content, the size is set by the layout and changing it is an error.
		*/
		void SetTransform(const NodeTransform& transform);
		void SetScale(float newScale);
		const NodeFinalTransform& GetFinalTransform() const;
		const NodeTransform& GetTransform() const;
		float GetFinalScale() const;

		Vec2f TransformFromLocalToFinalSpace(Vec2f point) const;
		Vec2f TransformFromFinalToLocalSpace(Vec2f point) const;

		void Disable();
		void Enable();
		void SetEnabledFlag(bool newEnabledFlag);
		/**
		* @returns If the node is enabled returns true, otherwise false. For a node to be enabled all of its ancestors must be enabled and its enabled flag must be set, otherwise it is disabled. Not same as GetNodeEnabledFlag().
		*/
		bool IsEnabled() const;
		/**
		* @returns If the node enabled flag is set returns true, otherwise false. The nodes enabled state depends on the enabled flag and all of its ancestors enabled states.
		*/
		bool GetNodeEnabledFlag() const;

		/**
		* @brief Sets whether the children of this node are clipped to the region set by SetChildrenClip, the node's
		* bounds by default. Clipping accumulates through the tree, a node is clipped by all of its clipping ancestors up
		* to the nearest screen node. Screen nodes reset clipping for their subtree.
		*/
		void SetClipChildrenFlag(bool newClipChildrenFlag);
		bool GetClipChildrenFlag() const;
		/**
		* @brief Sets the region the children are clipped to when the clip children flag is set. It follows the node's
		* size and scale, so it only needs to be set again when the region itself changes. Must not be called from
		* within Screen::Update (e.g. a FinalTransformUpdated handler) with a different value.
		*/
		void SetChildrenClip(const NodeChildrenClip& newChildrenClip);
		const NodeChildrenClip& GetChildrenClip() const;
		/**
		* @returns The region this node is allowed to draw in and be hit in. See NodeClipRect for the coordinate space.
		* Valid after the final transform has been updated.
		*/
		const NodeClipRect& GetClipRect() const;
		/**
		* @returns The region this node's children are allowed to draw in, in this node's frame. Same as GetClipRect()
		* unless the clip children flag is set, in which case it is also intersected with the children clip region.
		*/
		NodeClipRect GetChildrenClipRect() const;

		/**
		* @returns The layout positioning this node's children, or nullptr. A layout attaches itself to its owner when constructed.
		*/
		Layout* GetLayout() const;
		/**
		* @returns True if this node is an item of its parent's layout.
		*/
		bool IsManagedByLayout() const;
		/**
		* @brief Returns the size this node asks for when given 'available' space, both in the node's local units. An
		* infinite axis of 'available' means unbounded. Called by layouts from within Screen::Update, before the update
		* reaches this node. The default returns the size from the transform, with the axes this node's own layout fits
		* to content replaced by the content size. Must return a finite, non-negative size.
		*/
		virtual Vec2f Measure(Vec2f available);

		template<IsDerivedFrom<Component> C>
		C* GetComponent();
		ArrayView<Component&> GetComponents() const;

		/*
			TODO document
		*/
		void MarkTransformDirty();
		/*
			TODO document
		*/
		void MarkRenderDataDirty();

		virtual HitStatus HitTest(Vec2f localSpacePos);
		/*
			TODO document
		*/
		virtual void UpdateStyles(StyleManager& styleManager) { }
		/*
			TODO document
		*/
		virtual void UpdateTransform() {};
		/*
			TODO document
		*/
		virtual void UpdateRenderData() { }

		Node& operator=(const Node&) = delete;
		Node& operator=(Node&&) = delete;
	private:
		Screen& screen;
		Node* parent;
		Node* next;
		Node* prev;
		Array<Node&> children;

		Array<Component&> components;

		Layout* layout;
		//While the node is a layout item: the size it asks for, the transform's size is what the layout gave it
		Vec2f requestedSize;

		float scale;
		float finalScale;
		NodeTransform transform;
		NodeFinalTransform finalTransform;
		NodeClipRect clipRect;
		NodeChildrenClip childrenClip;

		bool isScreen : 1; //Set by the Screen constructor. Screen nodes reset clipping for their subtree
		bool clipChildren : 1;
		bool managedByLayout : 1; //Set while the node is an item of its parent's layout

		bool enabled : 1; //Stores weather this node is enabled, accounting for parent nodes
		bool enabledFlag : 1; //Stores weather this nodes enabled flag is on or off

		bool transformDirty : 1;
		bool finalTransformDirty : 1;		
		bool renderDataDirty : 1;

		bool descendantTransformDirty : 1;
		bool descendantFinalTransformDirty : 1;
		bool descendantRenderDataDirty : 1;

		Node(Screen& screen);

		static void InsertIntoTree(Node& target, Node& subtreeHead, Node& subtreeTail);
		static void RemoveFromTree(Node& subtreeHead, Node& subtreeTail);
			
		void AddComponent(Component& component);
		void RemoveComponent(Component& component);

		void MarkFinalTransformDirty();
		void PropagateEnabledState();

		friend class Screen;
		friend class Component;
		friend class RenderComponent;
		friend class Layout;
	};

	inline Node* Node::GetParent() const { return parent; }
	inline const NodeTransform& Node::GetTransform() const { return transform; }
	inline float Node::GetFinalScale() const { return finalScale; }
	inline const NodeFinalTransform& Node::GetFinalTransform() const { return finalTransform; }
	inline void Node::Disable() { SetEnabledFlag(false); }
	inline void Node::Enable() { SetEnabledFlag(true); }
	inline bool Node::IsEnabled() const { return enabled; }
	inline bool Node::GetNodeEnabledFlag() const { return enabledFlag; }
	inline bool Node::GetClipChildrenFlag() const { return clipChildren; }
	inline const NodeChildrenClip& Node::GetChildrenClip() const { return childrenClip; }
	inline Layout* Node::GetLayout() const { return layout; }
	inline bool Node::IsManagedByLayout() const { return managedByLayout; }
	inline const NodeClipRect& Node::GetClipRect() const { return clipRect; }
	inline Node* Node::GetNextNodeInTree() const { return next; }
	inline Node* Node::GetPreviousNodeInTree() const { return prev; }
	inline ArrayView<Node&> Node::GetChildren() const { return children; }
	inline ArrayView<Component&> Node::GetComponents() const
	{
		return components;
	}
	template<IsDerivedFrom<Component> C>
	inline C* Node::GetComponent()
	{
		for (auto& component : components)
			if (auto c = dynamic_cast<C*>(&component))
				return c;
		return nullptr;
	}
}