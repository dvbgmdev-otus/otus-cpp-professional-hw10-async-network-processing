#include <iostream>

#include <boost/asio/io_context.hpp>

#include "cli_args.h"
#include "tcp_server.h"

namespace {

constexpr int EXIT_SUCCESS_CODE = 0;
constexpr int EXIT_ERROR_CODE = 1;

}  // namespace

int main(int argc, const char* const argv[]) {
    const CliArgsParseResult cli_args = parse_cli_args(argc, argv);
    if (!cli_args.success) {
        std::cerr << cli_args.error << '\n';
        return EXIT_ERROR_CODE;
    }

    boost::asio::io_context io_context;
    TcpServer server(io_context, cli_args.port, cli_args.block_size);
    server.start();
    io_context.run();

    return EXIT_SUCCESS_CODE;
}
