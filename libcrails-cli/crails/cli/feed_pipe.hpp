#pragma once
#include <future>
#include <optional>
#include <string>
#include <boost/asio/buffer.hpp>
#include <boost/asio/write.hpp>
#ifndef _WIN32
# include <csignal>
# include <pthread.h>
#endif

namespace Crails
{
  template<typename PIPE>
  std::future<void> feed_pipe(PIPE& pipe, const std::optional<std::string>& input)
  {
    if (!input)
      return std::future<void>();
    return std::async(std::launch::async, [&pipe, &input]()
    {
      boost::system::error_code error;
#ifndef _WIN32
      // SIGPIPE would kill this process if the spawned process didn't read the pipe's content
      sigset_t signals;

      sigemptyset(&signals);
      sigaddset(&signals, SIGPIPE);
      pthread_sigmask(SIG_BLOCK, &signals, nullptr);
#endif
      boost::asio::write(pipe, boost::asio::buffer(*input), error);
      pipe.close();
    });
  }
}
