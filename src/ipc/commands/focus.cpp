#include "command_impl.hpp"
#include <wayfire/view-helpers.hpp>

Json::Value focus_handler(int argc, char **argv, command_handler_context *ctx)
{
    (void)argc;
    (void)argv;

    if (!wf::get_core().output_layout->get_num_outputs())
    {
        return ipc_json::command_result(RETURN_INVALID_PARAMETER,
            "Can't run this command while there's no outputs connected.");
    }

    Json::Value con = ctx->container;

    if (con.isNull())
    {
        return ipc_json::command_result(RETURN_INVALID_PARAMETER,
            "No matching container found.");
    }

    wayfire_view view = ipc_command::container_get_view(con);
    if (!view)
    {
        return ipc_json::command_result(RETURN_INVALID_PARAMETER,
            "Could not find view for container.");
    }

    view_bring_to_front(view);
    wf::get_core().seat->focus_view(view);

    return ipc_json::command_result(RETURN_SUCCESS);
}
