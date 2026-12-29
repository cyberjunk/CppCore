#pragma once

#include <CppCore.Test/Root.h>

namespace CppCore { namespace Test { namespace Containers
{
   /// <summary>
   /// Tests for Array.h in CppCore::Containers
   /// </summary>
   class Array
   {
   public:
      template<bool BULK>
      INLINE static bool modelid()
      {
         Model::Array::Fix::ST<MAXMODELS> arr;
         size_t stack[MAXMODELS*4];
         size_t idx;
         Model* model;

         resetModels();

         if (BULK)
         {
            if (arr.pushBack(modelptrs, MAXMODELS) != MAXMODELS)
               return false;
         }
         else
            for (size_t i = 0; i < MAXMODELS; i++)
               if (!arr.pushBack(&models[i]))
                  return false;

         // unordered: coded check
         if (arr.validateSorted<Model::ComparerId::OP2OP>()) return false;

         // unordered: manual check
         if (arr[0]->getId() != MODEL1_ID) return false;
         if (arr[1]->getId() != MODEL2_ID) return false;
         if (arr[2]->getId() != MODEL3_ID) return false;
         if (arr[3]->getId() != MODEL4_ID) return false;

         // removeAt check
         if (!arr.removeAt(model, 2)) return false;
         if (arr[0]->getId() != MODEL1_ID) return false;
         if (arr[1]->getId() != MODEL2_ID) return false;
         if (arr[2]->getId() != MODEL4_ID) return false;

         // insertAt check
         if (!arr.insertAt(model, 2)) return false;
         if (arr[0]->getId() != MODEL1_ID) return false;
         if (arr[1]->getId() != MODEL2_ID) return false;
         if (arr[2]->getId() != MODEL3_ID) return false;
         if (arr[3]->getId() != MODEL4_ID) return false;

         // unsorted lookup
         if (!arr.findIdxUnsortedById(MODEL3_ID, idx)) return false;
         if (idx != (size_t)2U) return false;

         // sort
         arr.sortById<MAXMODELS*4>(&stack[0]);

         // ordered: coded check
         if (!arr.validateSorted<Model::ComparerId::OP2OP>()) return false;

         // ordered: manual check
         if (arr[0]->getId() != ORDER1_ID) return false;
         if (arr[1]->getId() != ORDER2_ID) return false;
         if (arr[2]->getId() != ORDER3_ID) return false;
         if (arr[3]->getId() != ORDER4_ID) return false;

         // sorted lookup
         if (!arr.findIdxUnsortedById(ORDER3_ID, idx)) return false;
         if (idx != (size_t)2U) return false;

         // unsorted remove
         if (!arr.removeOneUnsortedById(ORDER3_ID, model, idx)) return false;
         if (arr[0]->getId() != ORDER1_ID) return false;
         if (arr[1]->getId() != ORDER2_ID) return false;
         if (arr[2]->getId() != ORDER4_ID) return false;

         // sorted remove
         if (!arr.removeOneSortedById(ORDER2_ID, model, idx)) return false;
         if (arr[0]->getId() != ORDER1_ID) return false;
         if (arr[1]->getId() != ORDER4_ID) return false;

         // all remove
         if (arr.removeAllById(ORDER1_ID) != (size_t)1U) return false;
         if (arr.removeAllById(ORDER4_ID) != (size_t)1U) return false;

         return true;
      }

      template<bool BULK>
      INLINE static bool modelname()
      {
         Model::Array::Fix::ST<MAXMODELS> arr;
         size_t stack[MAXMODELS*4];
         size_t idx;
         Model* model;

         resetModels();

         if (BULK)
         {
            if (arr.pushBack(modelptrs, MAXMODELS) != MAXMODELS)
               return false;
         }
         else
            for (size_t i = 0; i < MAXMODELS; i++)
               if (!arr.pushBack(&models[i]))
                  return false;

         // unordered: coded check
         if (arr.validateSorted<Model::ComparerName::OP2OP>()) return false;

         // unordered: manual check
         if (arr[0]->getName() != MODEL1_NAME) return false;
         if (arr[1]->getName() != MODEL2_NAME) return false;
         if (arr[2]->getName() != MODEL3_NAME) return false;
         if (arr[3]->getName() != MODEL4_NAME) return false;

         // unsorted lookup
         if (!arr.findIdxUnsortedByName(MODEL3_NAME, idx)) return false;
         if (idx != (size_t)2U) return false;

         // sort
         arr.sortByName<MAXMODELS*4>(&stack[0]);

         // ordered: coded check
         if (!arr.validateSorted<Model::ComparerName::OP2OP>()) return false;

         // ordered: manual check
         if (arr[0]->getName() != ORDER1_NAME) return false;
         if (arr[1]->getName() != ORDER2_NAME) return false;
         if (arr[2]->getName() != ORDER3_NAME) return false;
         if (arr[3]->getName() != ORDER4_NAME) return false;

         // sorted lookup
         if (!arr.findIdxSortedByName(ORDER3_NAME, idx)) return false;
         if (idx != (size_t)2U) return false;

         // unsorted remove
         if (!arr.removeOneUnsortedByName(ORDER3_NAME, model, idx)) return false;
         if (arr[0]->getName() != ORDER1_NAME) return false;
         if (arr[1]->getName() != ORDER2_NAME) return false;
         if (arr[2]->getName() != ORDER4_NAME) return false;

         // sorted remove
         if (!arr.removeOneSortedByName(ORDER2_NAME, model, idx)) return false;
         if (arr[0]->getName() != ORDER1_NAME) return false;
         if (arr[1]->getName() != ORDER4_NAME) return false;

         // all remove
         if (arr.removeAllByName(ORDER1_NAME) != (size_t)1U) return false;
         if (arr.removeAllByName(ORDER4_NAME) != (size_t)1U) return false;

         return true;
      }

      INLINE static bool insertalias()
      {
         CppCore::Array::Fix::ST<uint32_t, 4> a;
         for (size_t idx = 0; idx <= 3; idx++)
         {
            for (size_t src = 0; src < 4; src++)
            {
               for (uint32_t i = 0; i < 4; i++) a[i] = i;
               a.setLength(3);
               if (!a.insertAt(a[src], idx) || a.length() != 4) return false;
               for (size_t i = 0; i < 4; i++)
                  if (a[i] != (i == idx ? src : i - (i > idx))) return false;
            }
         }
         if (a.insertAt(a[2], 0)) return false;

         CppCore::Array::Dyn::ST<string> b(4);
         const string value(64, 'x');
         b.pushBack("first");
         b.pushBack("second");
         b.pushBack(value);
         if (b.insertAt(b[2], 4) || !b.pushFront(b[2])) return false;
         return b.length() == 4 && b[0] == value && b[1] == "first" && b[2] == "second" && b[3] == value;
      }

      INLINE static bool removeallalias()
      {
         CppCore::Array::Fix::ST<uint32_t, 6> a;
         const uint32_t values[] = { 2U, 1U, 1U, 3U, 4U, 1U };
         a.pushBack(values, 6);
         if (a.removeAll(a[2]) != 3 || a.length() != 3) return false;
         if (a.removeAll(1U) != 0 || a.length() != 3) return false;
         if (a[0] != 2U || a[1] != 3U || a[2] != 4U) return false;

         a.clear();
         a.pushBack(1U);
         a.pushBack(1U);
         if (a.removeAll(a[0]) != 2 || a.length() != 0) return false;
         if (a.removeAll(1U) != 0) return false;

         struct ByName
         {
            static bool nequal(const Model& model, const string& name) { return model.getName() != name; }
         };
         CppCore::Array::Fix::ST<Model, 3> b;
         b.pushBack(Model(1, "remove"));
         b.pushBack(Model(2, "keep"));
         b.pushBack(Model(3, "remove"));
         if (b.removeAll<string, ByName>(b[0].getName()) != 2) return false;
         return b.length() == 1 && b[0].getId() == 2;
      }

      INLINE static bool modelresize()
      {
         CppCore::Array::Dyn::ST<Model, true> arr(MAXMODELS);

         resetModels();

         for (size_t i = 0; i < MAXMODELS; i++)
            arr.pushBack(models[i]);

         if (arr[0] != models[0]) return false;
         if (arr[1] != models[1]) return false;
         if (arr[2] != models[2]) return false;
         if (arr[3] != models[3]) return false;

         arr.resize(2);
         if (arr.size()   != 2U)  return false;
         if (arr.length() != 2U)  return false;
         if (arr[0] != models[0]) return false;
         if (arr[1] != models[1]) return false;

         arr.resize(6);
         if (arr.size()   != 6U)  return false;
         if (arr.length() != 2U)  return false;

         for (size_t i = 0; i < MAXMODELS; i++)
            arr.pushBack(models[i]);

         if (arr.size()   != 6U)  return false;
         if (arr.length() != 6U)  return false;
         if (arr[0] != models[0]) return false;
         if (arr[1] != models[1]) return false;
         if (arr[2] != models[0]) return false;
         if (arr[3] != models[1]) return false;
         if (arr[4] != models[2]) return false;
         if (arr[5] != models[3]) return false;

         return true;
      }

      INLINE static bool integerresize()
      {
         CppCore::Array::Dyn::ST<uint32_t, false> arr(4);

         // init
         arr[0] = 3U;
         arr[1] = 0xFFFFFFFFU;
         arr[2] = 0x73FA81EBU;
         arr[3] = 1U;
         arr.setLength(4);

         // shrink
         arr.resize(2);
         if (arr.size()   != 2U)    return false;
         if (arr.length() != 2U)    return false;
         if (arr[0] != 3U)          return false;
         if (arr[1] != 0xFFFFFFFFU) return false;

         // grow
         arr.resize(6);
         if (arr.size()   != 6U)    return false;
         if (arr.length() != 2U)    return false;
         if (arr[0] != 3U)          return false;
         if (arr[1] != 0xFFFFFFFFU) return false;
         arr[2] = 0x3FA81EBCU;
         arr[3] = 0x00000009U;
         arr[4] = 0x3FA81EBCU;
         arr[5] = 0x00000007U;
         arr.setLength(6);

         if (arr.size()   != 6U)    return false;
         if (arr.length() != 6U)    return false;
         if (arr[0] != 3U)          return false;
         if (arr[1] != 0xFFFFFFFFU) return false;
         if (arr[2] != 0x3FA81EBCU) return false;
         if (arr[3] != 0x00000009U) return false;
         if (arr[4] != 0x3FA81EBCU) return false;
         if (arr[5] != 0x00000007U) return false;

         return true;
      }

      INLINE static bool integerbulk()
      {
         CppCore::Array::Dyn::ST<uint32_t, false> arr(4);
         uint32_t d[] = { 1, 2, 3, 4 };
         uint32_t r[] = { 0, 0, 0, 0 };
         if (arr.pushBack(d, 4) != 4) return false;
         for (size_t i = 0; i < 4; i++)
            if (arr[i] != d[i]) return false;
         if (arr.popBack(r, 4) != 4) return false;
         for (size_t i = 0; i < 4; i++)
            if (r[i] != d[i]) return false;
         return true;
      }

      INLINE static bool iterator()
      {
         size_t i = 0;
         resetModels();
         // FIXED SIZE
         Model::Array::Fix::ST<MAXMODELS> arr;
         for (size_t i = 0; i < MAXMODELS; i++)
            arr.pushBack(&models[i]);
         // iterator is reverse by default
         i = 0;
         for (Model* m : arr)
         {
            if (m->getId() != models[MAXMODELS-1-i].getId())
               return false;
            else
               i++;
         }
         // DYN SIZE
         Model::Array::Dyn::ST dyn(4);
         for (size_t i = 0; i < MAXMODELS; i++)
            dyn.pushBack(&models[i]);
         // iterator is reverse by default
         i = 0;
         for (Model* m : dyn)
         {
            if (m->getId() != models[MAXMODELS-1-i].getId())
               return false;
            else
               i++;
         }

         return true;
      }

   #ifndef CPPCORE_NO_THREADING
      template<bool BULK>
      INLINE static bool multithreaded()
      {
         resetModels();
         Model* m;
         // FIXED SIZE
         Model::Array::Fix::MT<MAXMODELS> arr;
         if (BULK)
         {
            if (arr.pushBack(modelptrs, MAXMODELS) != MAXMODELS)
               return false;

            if (arr.popBack(modelptrs, MAXMODELS) != MAXMODELS)
               return false;

            for (size_t i = 0; i < MAXMODELS; i++)
               if (modelptrs[i] != &models[i])
                  return false;
         }
         else
         {
            for (size_t i = 0; i < MAXMODELS; i++)
               if (!arr.pushBack(&models[i]))
                  return false;

            for (size_t i = 0; i < MAXMODELS; i++)
               if (!arr.popBack(m) || m != &models[MAXMODELS-1-i])
                  return false;
         }

          // DYN SIZE
         Model::Array::Dyn::MT<> dyn(MAXMODELS);
         if (BULK)
         {
            if (dyn.pushBack(modelptrs, MAXMODELS) != MAXMODELS)
               return false;

            if (dyn.popBack(modelptrs, MAXMODELS) != MAXMODELS)
               return false;

            for (size_t i = 0; i < MAXMODELS; i++)
               if (modelptrs[i] != &models[i])
                  return false;
         }
         else
         {
            for (size_t i = 0; i < MAXMODELS; i++)
               if (!dyn.pushBack(&models[i]))
                  return false;

            for (size_t i = 0; i < MAXMODELS; i++)
               if (!dyn.popBack(m) || m != &models[MAXMODELS-1-i])
                  return false;
         }

         return true;
      }
   #endif
   };
}}}

#if defined(CPPCORE_COMPILER_MSVC)
namespace CppCore { namespace Test { namespace VS { namespace Containers
{
   /// <summary>
   /// Visual Studio Test Class
   /// </summary>
   TEST_CLASS(Array)
   {
   public:
      TEST_METHOD(MODELID)        { Assert::AreEqual(true, CppCore::Test::Containers::Array::modelid<false>()); }
      TEST_METHOD(MODELID_BULK)   { Assert::AreEqual(true, CppCore::Test::Containers::Array::modelid<true>()); }
      TEST_METHOD(MODELNAME)      { Assert::AreEqual(true, CppCore::Test::Containers::Array::modelname<false>()); }
      TEST_METHOD(MODELNAME_BULK) { Assert::AreEqual(true, CppCore::Test::Containers::Array::modelname<true>()); }
      TEST_METHOD(INSERTALIAS)    { Assert::AreEqual(true, CppCore::Test::Containers::Array::insertalias()); }
      TEST_METHOD(REMOVEALLALIAS) { Assert::AreEqual(true, CppCore::Test::Containers::Array::removeallalias()); }
      TEST_METHOD(MODELRESIZE)    { Assert::AreEqual(true, CppCore::Test::Containers::Array::modelresize()); }
      TEST_METHOD(INTEGERRESIZE)  { Assert::AreEqual(true, CppCore::Test::Containers::Array::integerresize()); }

      TEST_METHOD(INTEGER_BULK)   { Assert::AreEqual(true, CppCore::Test::Containers::Array::integerbulk()); }
      TEST_METHOD(ITERATOR)       { Assert::AreEqual(true, CppCore::Test::Containers::Array::iterator()); }

   #ifndef CPPCORE_NO_THREADING
      TEST_METHOD(MULTITHREADED)  { Assert::AreEqual(true, CppCore::Test::Containers::Array::multithreaded<false>()); }
      TEST_METHOD(MULTITHREADED_BULK) { Assert::AreEqual(true, CppCore::Test::Containers::Array::multithreaded<true>()); }
   #endif
   };
}}}}
#endif
