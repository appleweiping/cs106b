/*
 * error.h  (vendored, non-graphical subset of the Stanford C++ Library)
 * ---------------------------------------------------------------------
 * Provides the ErrorException type and the error() function used
 * pervasively across CS106B assignment code. This is a clean-room
 * re-implementation of the small public surface CS106B relies on; it is
 * NOT the original Stanford source. See lib/vendor-stanford/README.md.
 */
#ifndef _stanford_error_h
#define _stanford_error_h

#include <stdexcept>
#include <string>

/*
 * An ErrorException is thrown by error(). It derives from std::logic_error
 * so that the SimpleTest harness (and std::terminate handlers) can report a
 * meaningful message.
 */
class ErrorException : public std::logic_error {
public:
    explicit ErrorException(const std::string& msg)
        : std::logic_error(msg), _msg(msg) {}

    const std::string& getMessage() const { return _msg; }

private:
    std::string _msg;
};

/*
 * Signals an unrecoverable error by throwing an ErrorException carrying msg.
 * Marked [[noreturn]] so the compiler knows control never returns; this lets
 * student code omit dummy return statements after error() calls.
 */
[[noreturn]] inline void error(const std::string& msg) {
    throw ErrorException(msg);
}

#endif // _stanford_error_h
