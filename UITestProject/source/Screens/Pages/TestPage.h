#pragma once
#include <functional>

/*
	Shared state every test page gets access to
*/
struct TestContext
{
	UI::Engine& engine;
	Graphics::Texture2D& texture;
	std::function<void(u8String)> setStatus;
};

/*
	Returns a transform anchored to the top-left corner of the parent. The y coordinate grows downward, which makes
	page layouts read like the screen.
*/
inline UI::NodeTransform At(float x, float y, float width = 0.0f, float height = 0.0f)
{
	return { .position = { x, -y }, .parentPivot = { 0.0f, 1.0f }, .pivot = { 0.0f, 1.0f }, .size = { width, height } };
}
/*
	Returns a transform centered in the parent, offset by (x, y) with y growing upward
*/
inline UI::NodeTransform Centered(float width, float height, float x = 0.0f, float y = 0.0f)
{
	return { .position = { x, y }, .parentPivot = { 0.5f, 0.5f }, .pivot = { 0.5f, 0.5f }, .size = { width, height } };
}
/*
	Returns a transform with only a size, for layout items whose position is set by the layout
*/
inline UI::NodeTransform Size(float width, float height)
{
	return { .size = { width, height } };
}

inline u8String ToU8(const String& string)
{
	return u8String(string.Ptr(), string.Count());
}

inline float DegreesToRadians(float degrees)
{
	return degrees * (static_cast<float>(Math::PI) / 180.0f);
}

void SetNodeRotation(UI::Node& node, float degrees);
void SetNodePosition(UI::Node& node, Vec2f position);

/*
	Same check the engine does when deciding whether a parent's clip rect carries over to a rotated child
*/
bool IsMultipleOf90Degrees(float degrees);

constexpr UI::StackLayout::Direction Vertical = UI::StackLayout::Direction::Vertical;
constexpr UI::StackLayout::Direction Horizontal = UI::StackLayout::Direction::Horizontal;

/*
	A StackLayout that sizes its owner to fit the items. Declared after the items it lists
*/
class FitStack : public UI::StackLayout
{
public:
	FitStack(UI::Node& owner, Direction direction, float spacing, ArrayView<UI::Node&> items);
};

/*
	A part of a page with a title, a frame holding the test, the expected result under the frame and the controls of the
	test under that. The section is as wide as the frame, the expected text wraps to that width
*/
class TestSection : public UI::Nodes::EmptyNode
{
public:
	TestSection(UI::Node& parent, Vec2f frameSize, u8String title, u8String expected);
private:
	UI::Nodes::Label titleLabel;
public:
	/*
		Parent of the nodes being tested
	*/
	UI::Nodes::Panel frame;
private:
	UI::Nodes::Label expectedLabel;
public:
	/*
		Parent of the sliders and buttons that drive the test, the page gives it a layout. Without one it's 0 x 0
	*/
	UI::Nodes::EmptyNode controls;
private:
	UI::StackLayout layout;
};

/*
	A slider with a name on the left and the current value on the right. The slider value is mapped to [min, max].
	Placed manually so the sliders of a column line up whatever the name lengths
*/
class ValueSlider : public UI::Nodes::EmptyNode
{
public:
	ValueSlider(UI::Node& parent, const UI::NodeTransform& transform, u8String name, float min, float max, float initial, StringView valueFormat, std::function<void(float)> changed);

	void SetValue(float value);
	float GetValue() const;
private:
	float min;
	float max;
	StringView valueFormat;
	std::function<void(float)> changed;

	UI::Nodes::Label nameLabel;
	UI::Nodes::Slider slider;
	UI::Nodes::Label valueLabel;

	void UpdateValueLabel();
};

/*
	Base class for a test page. A page is anchored to the top-left of the page area and stacks its title, its description
	and its content
*/
class TestPage : public UI::Nodes::EmptyNode
{
public:
	TestPage(UI::Node& parent, TestContext& context, u8String title, u8String description);

	TestContext& context;
private:
	UI::Nodes::Label titleLabel;
	UI::Nodes::Label descriptionLabel;
public:
	/*
		Parent of the page's rows of sections. Each page gives it a vertical FitStack listing its rows
	*/
	UI::Nodes::EmptyNode content;
private:
	FitStack layout;
};
