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
		* @brief Sets whether the children of this node are clipped to this node's bounds. Clipping accumulates through
		* the tree, a node is clipped by all of its clipping ancestors up to the nearest screen node. Screen nodes reset
		* clipping for their subtree.
		*/
		void SetClipChildrenFlag(bool newClipChildrenFlag);
		bool GetClipChildrenFlag() const;
		/**
		* @returns The region this node is allowed to draw in and be hit in. See NodeClipRect for the coordinate space.
		* Valid after the final transform has been updated.
		*/
		const NodeClipRect& GetClipRect() const;
		/**
		* @returns The region this node's children are allowed to draw in, in this node's frame. Same as GetClipRect()
		* unless the clip children flag is set, in which case it is also intersected with this node's bounds.
		*/
		NodeClipRect GetChildrenClipRect() const;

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

		float scale;
		float finalScale;
		NodeTransform transform;
		NodeFinalTransform finalTransform;
		NodeClipRect clipRect;

		bool isScreen : 1; //Set by the Screen constructor. Screen nodes reset clipping for their subtree
		bool clipChildren : 1;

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