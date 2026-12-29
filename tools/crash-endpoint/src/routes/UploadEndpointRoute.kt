package org.monoworks.tools.routes

import io.ktor.http.HttpStatusCode
import io.ktor.http.content.PartData
import io.ktor.http.content.forEachPart
import io.ktor.server.request.receiveMultipart
import io.ktor.server.response.respond
import io.ktor.server.routing.*
import io.ktor.utils.io.toByteArray
import kotlinx.io.files.Path
import kotlinx.serialization.SerialName
import kotlinx.serialization.Serializable
import kotlinx.serialization.json.Json
import java.io.ByteArrayInputStream
import java.io.ByteArrayOutputStream
import java.io.File
import java.util.UUID
import java.util.zip.ZipInputStream
import kotlin.uuid.ExperimentalUuidApi
import kotlin.uuid.Uuid

data class ReportLimits(
    val MaxZippedBytes: Long = 100L * 1024L * 1024L,
    val MaxTotalBytes: Long = 250L * 1024L * 1024L,
    val MaxZipEntries: Int = 100
)



final class CrashReport ( report: ByteArray, reportLimits: ReportLimits = ReportLimits() )
{
    private var m_ReportJSON: String? = null;
    private val m_ReportLimits: ReportLimits = reportLimits;
    private val m_ZippedReport: ByteArray = report;

    @Serializable
    data class CrashReportData(
        @SerialName("Application") val application: ApplicationInfo,
        @SerialName("Crash-Time") val crashTime: String,
        @SerialName("System") val system: SystemInfo
    )

    @Serializable
    data class ApplicationInfo(
        @SerialName("Build-Branch") val buildBranch: String,
        @SerialName("Build-Commit-Hash") val buildCommitHash: String,
        @SerialName("Client-Version") val clientVersion: String,
        @SerialName("Engine-Uptime") val engineUptime: Long,
        @SerialName("Engine-Version") val engineVersion: String,
        @SerialName("Graphics-API") val graphicsApi: Long
    )

    @Serializable
    data class SystemInfo(
        @SerialName("CPU-Architecture") val cpuArchitecture: String,
        @SerialName("Graphics-Vendor") val graphicsVendor: Long,
        @SerialName("Memory") val memory: MemoryInfo,
        @SerialName("Operating-System-Name") val operatingSystemName: String,
        @SerialName("Operating-System-Version") val operatingSystemVersion: String
    )

    @Serializable
    data class MemoryInfo(
        @SerialName("Engine") val engine: Long,
        @SerialName("Total") val total: Long,
        @SerialName("Used") val used: Long
    )

    init
    {

        val json = Json{ true };
        val JSONBytes = this.ExtractJSON();
        val jsonString = JSONBytes.toString();

        val deserialized = json.decodeFromString<CrashReportData>( jsonString );
        



    }

    @OptIn(ExperimentalUuidApi::class)
    public fun Store( dirPath: Path )
    {
        val uuid = Uuid.generateV7().toString();
        val file = File(dirPath.toString()).resolve(uuid);

        file.parentFile?.mkdirs();
        file.createNewFile();

        file.writeBytes( m_ZippedReport );




        // x generate UUID
        // x save report with the UUID as name at dirPath
        // build up a query using the information from m_ReportJSON and link to the file/UUID
        // store the query in a database
    }

    private fun ExtractJSON(): ByteArray?
    {
        require(m_ZippedReport.size <= m_ReportLimits.MaxZippedBytes )
        {
            "Compressed report to large";
        }

        var entries = 0;

        ZipInputStream(ByteArrayInputStream(m_ZippedReport)).use { zipInputStream ->
            val buffer = ByteArray(zipInputStream.available());

            while (true)
            {
                val entry = zipInputStream.nextEntry ?: break;
                entries++;

                if (entry.name != "report.json" || entry.isDirectory )
                {
                    zipInputStream.close();
                    continue;
                }

                val output = ByteArrayOutputStream();
                var totalBytes = 0;

                while (true)
                {
                    val read = zipInputStream.read(buffer);

                    if (read == -1) break;

                    totalBytes += read;

                    require( totalBytes <= m_ReportLimits.MaxZippedBytes )
                    {
                        "report.json is too large";
                    }

                    output.write(buffer, 0, read);

                }

                zipInputStream.close();
                return output.toByteArray();

            }
        }
        return null;
    };
}

fun Route.ReceiveReport( )
{
    post("/upload")
    {
        val conf = call.application.environment.config;

        val limits = ReportLimits(
            MaxZippedBytes = conf.propertyOrNull("monoworks.reports.maxZippedBytes")?.getString()?.toLong() ?: (100L * 1024L * 1024L),
            MaxTotalBytes = conf.propertyOrNull("monoworks.reports.maxTotalBytes")?.getString()?.toLong() ?: (250L * 1024L * 1024L),
            MaxZipEntries = conf.propertyOrNull("monoworks.reports.maxZipEntries")?.getString()?.toInt() ?: 100
        );

        val multipartDat  = call.receiveMultipart();
        var report: ByteArray? = null;

        multipartDat.forEachPart { part ->
            if (part is PartData.FileItem)
            {
                report = part.provider().toByteArray()
            };
            part.release()
        }

        if (report == null)
        {
            call.respond(HttpStatusCode.BadRequest)
            return@post;
        }

        val crashReport = CrashReport( report, limits );
        crashReport.Store( Path(conf.propertyOrNull("monoworks.server.reportDir")?.getString() ?: "reports/") );



    }

}