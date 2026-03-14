/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/io_reader.h"
#include "../base/io_writer.h"
#include <TopoDS_Shape.hxx>

namespace AudeX {
	namespace IO {

		// Reader for OpenCascade BRep file format
		class OccBRepReader : public Reader {
		public:
			bool readFile(const FilePath& filepath, TaskProgress* progress) override;
			TDF_LabelSequence transfer(DocumentPtr doc, TaskProgress* progress) override;
			void applyProperties(const PropertyGroup*) override {}

		private:
			TopoDS_Shape m_shape;
			FilePath m_baseFilename;
		};

		// Writer for OpenCascade BRep file format
		class OccBRepWriter : public Writer {
		public:
			bool transfer(Span<const ApplicationItem> appItems, TaskProgress* progress) override;
			bool writeFile(const FilePath& filepath, TaskProgress* progress) override;
			void applyProperties(const PropertyGroup*) override {}

		private:
			TopoDS_Shape m_shape;
		};

	} // namespace IO
} // namespace AudeX
