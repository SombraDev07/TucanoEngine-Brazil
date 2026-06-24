// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <daRg/tuc_renderObject.h>
#include <daRg/tuc_renderState.h>
#include <daRg/tuc_element.h>
#include <daRg/tuc_helpers.h>
#include <daRg/tuc_stringKeys.h>

#include "robjBrowser.h"

#include <gui/tuc_stdGuiRender.h>

#include <webBrowserHelper/webBrowser.h>

namespace darg
{

bool RobjParamsBrowser::load(const Element *elem)
{
  color = elem->props.getColor(elem->csk->color);
  return true;
}


void RenderObjectBrowser::render(StdGuiRender::GuiContext &ctx, const Element *elem, const ElemRenderData *rdata,
  const RenderState &render_state)
{
  G_UNUSED(render_state);
  G_UNUSED(elem);
  RobjParamsBrowser *params = static_cast<RobjParamsBrowser *>(rdata->params);
  G_ASSERT(params);
  if (webbrowser::get_helper()->hasTexture())
  {
    ctx.set_color(params->color);

    ctx.set_texture(webbrowser::get_helper()->getTexture(), webbrowser::get_helper()->getSampler());
    ctx.render_rect_t(rdata->pos, rdata->pos + rdata->size);
  }
}

} // namespace darg
