#pragma once

#include <CppCore.Test/Root.h>

namespace CppCore { namespace Test { namespace Hash
{
   class GHASH
   {
   public:
      INLINE static bool test1()
      {
         // GCM test case 2: ciphertext followed by the bit lengths.
         const uint8_t data[32] = {
            0x03,0x88,0xda,0xce,0x60,0xb6,0xa3,0x92,0xf3,0x28,0xc2,0xb9,0x71,0xb2,0xfe,0x78,
            0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0x80
         };
         const uint8_t expected[16] = {
            0xf3,0x8c,0xbb,0x1a,0xd6,0x92,0x23,0xdc,0xc3,0x45,0x7a,0xe5,0xb6,0xb0,0xf8,0x85
         };
         CppCore::GHASH::Digest digest;
         if (!CppCore::GHASH::hashMem(data, sizeof(data), digest) ||
             ::memcmp(&digest, expected, 16))
            return false;

         CppCore::GHASH hash(0x80, 0, 0, 0);
         for (size_t i = 0; i <= sizeof(data); i++)
         {
            hash.reset();
            hash.step(data, i);
            hash.padZeros(); // Further input must still extend the same block.
            hash.step(data + i, sizeof(data) - i);
            hash.finish(digest);
            if (::memcmp(&digest, expected, 16))
               return false;
         }

         // The field identity makes zero padding directly observable.
         hash.reset(0x80, 0, 0, 0);
         hash.step(data, 3);
         hash.finish(digest);
         const uint8_t padded[16] = {0x03,0x88,0xda};
         if (::memcmp(&digest, padded, 16))
            return false;

         CppCore::GHASH identity(0x80, 0, 0, 0);
         uint8_t out[18] = {};
         identity.step(data, 3);
         identity.finish(out + 1);
         return !out[0] && !out[17] && !::memcmp(out + 1, padded, 16);
      }
   };
}}}

#if defined(CPPCORE_COMPILER_MSVC)
namespace CppCore { namespace Test { namespace VS { namespace Hash
{
   TEST_CLASS(GHASH)
   {
   public:
      TEST_METHOD(TEST1) { Assert::AreEqual(true, CppCore::Test::Hash::GHASH::test1()); }
   };
}}}}
#endif
