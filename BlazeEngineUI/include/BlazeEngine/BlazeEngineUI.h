#pragma once

#include "BlazeEngine/UI/Text/CharacterSet.h"
#include "BlazeEngine/UI/Core/Engine.h"

#include "BlazeEngine/UI/Components/ButtonComponent.h"
#include "BlazeEngine/UI/Components/CursorRenderComponent.h"
#include "BlazeEngine/UI/Components/ImageRenderComponent.h"
#include "BlazeEngine/UI/Components/PanelRenderComponent.h"
#include "BlazeEngine/UI/Components/TextInputComponent.h"
#include "BlazeEngine/UI/Components/TextRenderComponent.h"

#include "BlazeEngine/UI/Core/NodeTransform.h"
#include "BlazeEngine/UI/Core/NodeFinalTransform.h"
#include "BlazeEngine/UI/Core/NodeTreeIterator.h"
#include "BlazeEngine/UI/Core/NodeTreeView.h"
#include "BlazeEngine/UI/Core/Node.h"
#include "BlazeEngine/UI/Core/Screen.h"


#include "BlazeEngine/UI/Text/CharacterSet.h"
#include "BlazeEngine/UI/Text/Font.h"
#include "BlazeEngine/UI/Text/FontAtlas.h"
#include "BlazeEngine/UI/Text/FontFace.h"
#include "BlazeEngine/UI/Text/FontGlyphRasterizer.h"
#include "BlazeEngine/UI/Text/FontManager.h"
#include "BlazeEngine/UI/Text/SingleLineTextShaper.h"
#include "BlazeEngine/UI/Text/TextCursorControl.h"
#include "BlazeEngine/UI/Text/TextInputControl.h"
#include "BlazeEngine/UI/Text/TextSeparations.h"
#include "BlazeEngine/UI/Text/TextShaper.h"
#include "BlazeEngine/UI/Text/TextStyle.h"
#include "BlazeEngine/UI/Text/WrappedLineTextShaper.h"

#include "BlazeEngine/UI/Debug/UIDebugLayer.h"

#include "BlazeEngine/UI/Graphics/IGraphicsSystem.h"
#include "BlazeEngine/UI/Graphics/RenderComponent.h"
#include "BlazeEngine/UI/Graphics/Renderers/TextRendererBase.h"
#include "BlazeEngine/UI/Graphics/Renderers/AntialiasedTextRenderer.h"
#ifdef GRAPHICS_OPENGL
#include "BlazeEngine/UI/Graphics/Renderers/OpenGL/AntialiasedTextRenderer_OpenGL.h"
#endif

#include "BlazeEngine/UI/Input/IInputSystem.h"
#include "BlazeEngine/UI/Input/InputComponent.h"

#include "BlazeEngine/UI/Layout/Layout.h"
#include "BlazeEngine/UI/Layout/StackLayout.h"
#include "BlazeEngine/UI/Layout/GridLayout.h"

#include "BlazeEngine/UI/Nodes/EmptyNode.h"
#include "BlazeEngine/UI/Nodes/Panel.h"
#include "BlazeEngine/UI/Nodes/Image.h"
#include "BlazeEngine/UI/Nodes/Label.h"
#include "BlazeEngine/UI/Nodes/LabeledButton.h"
#include "BlazeEngine/UI/Nodes/PanelButton.h"
#include "BlazeEngine/UI/Nodes/Slider.h"
#include "BlazeEngine/UI/Nodes/TextInput.h"
#include "BlazeEngine/UI/Nodes/FloatInput.h"