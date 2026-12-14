#pragma once

#include <mutex>
#include <thread>
#include <SDL3/SDL.h>

#include "BlazeEngine/Runtime/BlazeEngineContext.h"
#include <BlazeEngine/Core/String/String.h>
#include "BlazeEngine/Core/String/UnicodeChar.h"
#include "BlazeEngine/Core/Container/Array.h"
#include "BlazeEngine/Core/Container/List.h"
#include "BlazeEngine/Core/Container/DualList.h"
#include "BlazeEngine/Core/Container/Map.h"
#include "BlazeEngine/Core/Container/Set.h"
#include "BlazeEngine/Core/Container/VirtualList.h"
#include "BlazeEngine/Core/Container/VirtualMap.h"
#include "BlazeEngine/Core/Common/EventQueue.h"
#include "BlazeEngine/Core/Event/EventDispatcher.h"
#include "BlazeEngine/Core/Event/EventHandlerData.h"

#include "BlazeEngine/Runtime/IO/Window.h"
#include "BlazeEngine/Runtime/App/AppRuntimeThread.h"