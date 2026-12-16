
#ifndef DATACORE_ENGINE_HPP
#define DATACORE_ENGINE_HPP

namespace datacore
{
	class DataEngine {
		private:
			bool initialized_{ false };
		public:
			DataEngine();

			void initialize();

			[[nodiscard]] bool is_initialized() const;

	};
}


#endif
