#pragma once
#include <string>
#include <cstdint>

namespace aegis {
    
    struct AgentInstruction {
        uint64_t tool_signature;
        uint64_t state_checksum;
        size_t payload_size;
    };

    class InstructionRouter {
    public:
        InstructionRouter() = default;
        ~InstructionRouter() = default;

        // The Security Guard: Intercepts instruction before Python sees it
        bool scan_and_evaluate(const AgentInstruction& instruction);
        
        // Applies backpressure to prevent CPU choking at the application layer
        void apply_compute_smoothing();

        // Hard-kills the socket descriptor if a rogue loop is detected
        void block_and_sever(int socket_fd);

    private:
        size_t max_allowed_recursion = 3; 
        
        // TODO: Integrate VFS Ledger reference for state checkpointing
    };
}
