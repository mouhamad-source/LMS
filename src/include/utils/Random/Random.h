#ifndef _RANDOM_H_
#define _RANDOM_H_
#include <vector>
#include <memory>
namespace MouSoun
{
	namespace LMS 
	{
        class Random {
        protected:
            std::vector<uint8_t> salt;
            typedef struct
            {
                int d;
                int m;
                int y;
            }Date;
            Date* d = new Date();
            uint64_t rotl(uint64_t x, int r);
        public:
            Random(int d, int m, int y);
            virtual void generate() = 0;
            virtual ~Random() {}
            std::vector<uint8_t> GetSalt();
        private:

            void fill_date(int d, int m, int y);
        };
        class Random1 : public Random
        {
        public:
            Random1(int d, int m, int y) :Random(d, m, y) {}
            ~Random1() { delete d; };
            void  generate() override;
        };
        class Random2 : public Random
        {
        public:
            Random2(int d, int m, int y) :Random(d, m, y) {}
            ~Random2() { delete d; }
            void  generate() override;
        };
        class Random3 : public Random
        {
        public:
            Random3(int d, int m, int y) :Random(d, m, y) {}
            ~Random3() { delete d; }
            void  generate() override;
        };
        class Random4 : public Random
        {
        public:
            Random4(int d, int m, int y) :Random(d, m, y) {}
            ~Random4() { delete d; }
            void  generate() override;
        };
        class Random5 : public Random
        {
        public:
            Random5(int d, int m, int y) :Random(d, m, y) {}
            ~Random5() { delete d; }
            void  generate() override;
        };
        class Random6 : public Random
        {
        public:
            Random6(int d, int m, int y) :Random(d, m, y) {}
            ~Random6() { delete d; }
            void generate() override;
        };
        class Random7 : public Random
        {
        public:
            Random7(int d, int m, int y) :Random(d, m, y) {}
            ~Random7() { delete d; }
            void  generate() override;
        };
        class Random8 : public Random
        {
        public:
            Random8(int d, int m, int y) :Random(d, m, y) {}
            ~Random8() { delete d; }
            void  generate() override;
        private:
            uint64_t xorshift64(uint64_t& state);
        };
        class Random9 : public Random
        {
        public:
            Random9(int d, int m, int y) :Random(d, m, y) {}
            ~Random9() { delete d; }
            void generate() override;
        };
        class Random10 : public Random
        {
        public:
            Random10(int d, int m, int y) :Random(d, m, y) {}
            ~Random10() { delete d; }
            void  generate() override;
        };
        class Random11 : public Random
        {
        public:
            Random11(int d, int m, int y) :Random(d, m, y) {}
            ~Random11() { delete d; }
            void  generate() override;
        };
        class Random12 : public Random
        {
        public:
            Random12(int d, int m, int y) :Random(d, m, y) {}
            ~Random12() { delete d; }
            void  generate() override;
        };

        std::unique_ptr<Random> GetRandom(int d, int m, int y);

	}
}
#endif // !RANDOM_H
