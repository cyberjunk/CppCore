#pragma once

#include <CppCore/Hash/Hash.h>

namespace CppCore
{
   /// <summary>
   /// GHASH (NIST SP 800-38D). The default subkey is public.
   /// The raw digest is not a standalone authentication tag.
   /// </summary>
   class GHASH : public Hash<GHASH, Block128>
   {
   public:
      using Base  = Hash<GHASH, Block128>;
      using Block = Block128;
      using State = Block128;
      using Base::step;
      using Base::hash;

   protected:
      friend Base;

      CPPCORE_ALIGN16 static constexpr const uint8_t PADDING[16] = {};

      // AES-128 encryption of zero under the zero key, in Block128::u32 order.
      static constexpr const uint32_t SEED1 = 0xD44BE966;
      static constexpr const uint32_t SEED2 = 0x3B2C8AEF;
      static constexpr const uint32_t SEED3 = 0x59FA4C88;
      static constexpr const uint32_t SEED4 = 0x2E2B34CA;

      CPPCORE_ALIGN16 Block    mKey;
      CPPCORE_ALIGN16 State    mState;
      CPPCORE_ALIGN16 Block    mBlock;
      CPPCORE_ALIGN8  size_t   mBlockSize;
      CPPCORE_ALIGN8  uint64_t mTotalSize;

      INLINE void transform()
      {
         // Multiply (state XOR block) by H in GF(2^128), MSB first.
         uint64_t hi = CppCore::loadr64(&mKey.u64[0]);
         uint64_t lo = CppCore::loadr64(&mKey.u64[1]);
         uint64_t zhi = 0, zlo = 0;
         CppCore::xor_(mState, mBlock, mState);
         for (size_t i = 0; i < Block::N64; i++)
         {
            uint64_t x = CppCore::loadr64(&mState.u64[i]);
            for (size_t j = 0; j < 64; j++, x <<= 1)
            {
               const uint64_t mask = 0ULL - (x >> 63);
               zhi ^= hi & mask;
               zlo ^= lo & mask;
               const uint64_t reduce = 0xE100000000000000ULL & (0ULL - (lo & 1ULL));
               lo = (lo >> 1) | (hi << 63);
               hi = (hi >> 1) ^ reduce;
            }
         }
         CppCore::storer64(&mState.u64[0], zhi);
         CppCore::storer64(&mState.u64[1], zlo);
      }

      INLINE size_t padSize() const
      {
         return mBlockSize ? Base::padSize(sizeof(mBlock), mBlockSize, 0) : 0;
      }

   public:
      static constexpr const size_t DIGESTSIZE = sizeof(Digest);
      static constexpr const size_t BLOCKSIZE  = sizeof(Block);

      INLINE explicit GHASH(
         const uint32_t s0 = SEED1,
         const uint32_t s1 = SEED2,
         const uint32_t s2 = SEED3,
         const uint32_t s3 = SEED4)
      {
         reset(s0, s1, s2, s3);
      }

      /// <summary>
      /// Starts a new hash with the supplied or default seeds.
      /// </summary>
      INLINE void reset(
         const uint32_t s0 = SEED1,
         const uint32_t s1 = SEED2,
         const uint32_t s2 = SEED3,
         const uint32_t s3 = SEED4)
      {
         mKey.u32[0] = s0;
         mKey.u32[1] = s1;
         mKey.u32[2] = s2;
         mKey.u32[3] = s3;
         CppCore::clear(mState);
         mBlockSize = 0;
         mTotalSize = 0;
      }

      /// <summary>
      /// Processes whole blocks at a block boundary.
      /// </summary>
      INLINE void blockstep(const void* data, size_t length)
      {
         Base::blockstep(data, length, mBlock, mBlockSize, mTotalSize);
      }

      INLINE void step(const void* data, size_t length)
      {
         Base::step(data, length, mBlock, mBlockSize, mTotalSize);
      }

      /// <summary>
      /// Zero-pads and processes a partial block at a GHASH field boundary.
      /// </summary>
      INLINE void finish()
      {
         step(PADDING, padSize());
      }

      /// <summary>
      /// Zero-pads the last block. No length block is appended automatically.
      /// </summary>
      INLINE void finish(Digest& digest)
      {
         this->thiss().finish();
         digest = mState;
      }

      /// <summary>
      /// Finish hash calculations. Writes 16 bytes to digest.
      /// </summary>
      INLINE void finish(void* digest)
      {
         this->thiss().finish();
         Memory::singlecopy128<1,16>(digest, &mState);
      }
   };
}
